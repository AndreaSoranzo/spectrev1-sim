#include "core.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* TODO: funzioni di appoggio (static):
   - checkpoint_save / arch_rollback  (ripristina SOLO registri e pc,
     NON la cache e NON la memoria: qui vive la vulnerabilita')
   - gestione della branch: predizione, speculazione fino a risoluzione
     o a rob_window_size istruzioni, poi rollback se sbagliata
   - contromisure: fence (stop speculazione dopo la branch),
     index mask (gestita nel programma o nel core) */

static int64_t max_i64(int64_t a, int64_t b) { return (a > b) ? a : b; }

static int64_t max_i64_3(int64_t a, int64_t b, int64_t core) { return max_i64(max_i64(a, b), core); }

static int32_t read_reg(const Core *core, int reg) {
    if (reg <= 0 || reg >= NUM_REGS)
        return 0;
    return core->arch.regs[reg];
}

static void write_reg(Core *core, int reg, int32_t val, int64_t ready_at) {
    if (reg <= 0 || reg >= NUM_REGS)
        return; // x0 is always 0 no matter what
    core->arch.regs[reg] = val;
    core->reg_ready[reg] = ready_at;
}

// TODO: add cache latency and logic
static void step_instruction(Core *core, const Instruction *ins) {
    int64_t t_fetch = core->cycle;
    int64_t t_issue;
    int64_t t_done;
    int next_pc = core->arch.pc + 1;

    switch (ins->op) {
    case OP_ADD:
    case OP_SUB: {
        t_issue = max_i64_3(t_fetch, core->reg_ready[ins->rs1], core->reg_ready[ins->rs2]); // max issue time
        t_done = t_issue + (int64_t)core->cfg->alu_latency;                                 // sum issue + alu time
        int32_t a = read_reg(core, ins->rs1);                                               // operand 1
        int32_t b = read_reg(core, ins->rs2);                                               // operand 2
        /*
        calculate, we use uint trick to wrap around in case of overflow. This still works with negative numbers
        because it auto wraps and that we convert beck to signed
        */
        int32_t res = (ins->op == OP_ADD) ? (int32_t)((uint32_t)a + (uint32_t)b) : (int32_t)((uint32_t)a - (uint32_t)b);
        write_reg(core, ins->rd, res, t_done); // insert value
        core->cycle = t_issue + 1;
        break;
    }

    case OP_ADDI: {
        t_issue = max_i64(t_fetch, core->reg_ready[ins->rs1]);
        t_done = t_issue + (int64_t)core->cfg->alu_latency;
        int32_t a = read_reg(core, ins->rs1);
        int32_t res = (int32_t)((uint32_t)a + (uint32_t)ins->imm);
        write_reg(core, ins->rd, res, t_done);
        core->cycle = t_issue + 1;
        break;
    }

    case OP_ANDI: {
        t_issue = max_i64(t_fetch, core->reg_ready[ins->rs1]);
        t_done = t_issue + (int64_t)core->cfg->alu_latency;
        int32_t a = read_reg(core, ins->rs1);
        write_reg(core, ins->rd, a & (int32_t)ins->imm, t_done);
        core->cycle = t_issue + 1;
        break;
    }

    case OP_SLLI: {
        t_issue = max_i64(t_fetch, core->reg_ready[ins->rs1]);
        t_done = t_issue + (int64_t)core->cfg->alu_latency;
        uint32_t a = (uint32_t)read_reg(core, ins->rs1);
        int32_t res = (int32_t)(a << (ins->imm & 31)); // logical shift so 31 wrap around back to 0 (we use %)
        write_reg(core, ins->rd, res, t_done);
        core->cycle = t_issue + 1;
        break;
    }

    case OP_LW: {
        t_issue = max_i64(t_fetch, core->reg_ready[ins->rs1]);
        uint32_t addr = (uint32_t)read_reg(core, ins->rs1) + (uint32_t)ins->imm;
        uint32_t val = 0;
        if (memory_read(core->memory, addr, &val) != 0) {
            core->error = -2;
            core->halted = 1;
            return;
        }
        t_done = t_issue + (int64_t)core->cfg->mem_hit_latency;
        write_reg(core, ins->rd, (int32_t)val, t_done);
        core->cycle = t_issue + 1;
        break;
    }

    case OP_SW: {
        t_issue = max_i64_3(t_fetch, core->reg_ready[ins->rs1], core->reg_ready[ins->rs2]);
        uint32_t addr = (uint32_t)read_reg(core, ins->rs1) + (uint32_t)ins->imm;
        uint32_t val = (uint32_t)read_reg(core, ins->rs2);
        if (memory_write(core->memory, addr, val) != 0) {
            core->error = -2;
            core->halted = 1;
            return;
        }
        core->cycle = t_issue + 1;
        break;
    }

    case OP_BEQ:
    case OP_BNE:
    case OP_BLT:
    case OP_BGE: {
        t_issue = max_i64_3(t_fetch, core->reg_ready[ins->rs1], core->reg_ready[ins->rs2]);
        int32_t a = read_reg(core, ins->rs1);
        int32_t b = read_reg(core, ins->rs2);
        int taken = 0;
        if (ins->op == OP_BEQ)
            taken = (a == b);
        else if (ins->op == OP_BNE)
            taken = (a != b);
        else if (ins->op == OP_BLT)
            taken = (a < b);
        else if (ins->op == OP_BGE)
            taken = (a >= b);

        if (taken)
            next_pc = ins->br_target;
        // TODO: add speculation
        core->cycle = t_issue + (int64_t)core->cfg->alu_latency;
        break;
    }

    case OP_JAL: {
        write_reg(core, ins->rd, (int32_t)next_pc, t_fetch + 1); // save current pc
        next_pc = ins->br_target;
        core->cycle = t_fetch + 1;
        break;
    }

    case OP_CBO_FLUSH: {
        // TODO: add cache
        core->cycle = t_fetch + 1;
        break;
    }

    case OP_RDCYCLE: {
        int64_t drain = t_fetch;
        for (int i = 1; i < NUM_REGS; i++) {
            drain = max_i64(drain, core->reg_ready[i]);
        }
        write_reg(core, ins->rd, (int32_t)drain, drain + 1);
        core->cycle = drain + 1;
        break;
    }

    case OP_FENCE: {
        int64_t drain = t_fetch;
        for (int i = 1; i < NUM_REGS; i++) {
            drain = max_i64(drain, core->reg_ready[i]);
        }
        core->cycle = drain + 1; // immediately update the cycle to simulate the wait
        break;
    }

    case OP_ECALL: {
        core->halted = 1;
        core->cycle = t_fetch + 1;
        return;
    }

    default: {
        core->error = -3;
        core->halted = 1;
        return;
    }
    }

    core->arch.pc = next_pc;
}
#include <stdio.h>
void core_init(Core *core, const Config *cfg, const Program *prog) {
    memset(core, 0, sizeof(*core));
    core->cfg = cfg;
    core->prog = prog;
    core->cycle = 0;
    core->halted = 0;
    memory_init(&core->memory, MEM_DEFAULT_SIZE);
    if (!core->memory) {
        core->error = -1;
        core->halted = 1;
    }
}

void core_free(Core *core) {
    memory_free(&core->memory);
    /* TODO: liberare predictor, tracer */
}

RunResult core_run(Core *core) {
    RunResult res = {0};

    while (!core->halted) {
        // health checks
        if ((uint64_t)core->cycle >= (uint64_t)core->cfg->max_cycles) {
            core->error = -4;
            core->halted = 1;
            break;
        }
        if (core->arch.pc < 0 || core->arch.pc >= core->prog->count) {
            core->error = -5;
            core->halted = 1;
            break;
        }
        step_instruction(core, &core->prog->insts[core->arch.pc]);
    }

    res.final_state = core->arch;
    res.cycles = core->cycle;
    res.status = core->error;
    return res;
}
