#include "check.h"
#include "config.h"
#include "core.h"
#include "isa.h"
#include "memory.h"
#include <stdio.h>

static RunResult run_prog(Instruction *insts, int count, const Config *cfg, Core *out_core) {
    Program prog = {insts, count};
    core_init(out_core, cfg, &prog);
    return core_run(out_core);
}

static void test_alu_and_x0(void) {
    Config cfg = config_default();
    Instruction insts[] = {{OP_ADDI, 1, 0, -1, 10, -1, 1}, // x1 = 10
                           {OP_ADDI, 2, 0, -1, 3, -1, 2},  // x2 = 3
                           {OP_ADD, 3, 1, 2, 0, -1, 3},    // x3 = 13
                           {OP_SUB, 4, 1, 2, 0, -1, 4},    // x4 = 7
                           {OP_ANDI, 5, 3, -1, 7, -1, 5},  // x5 = 13 & 7 = 5
                           {OP_SLLI, 6, 2, -1, 2, -1, 6},  // x6 = 3 << 2 = 12
                           {OP_ADDI, 0, 0, -1, 99, -1, 7}, // x0 == 99 but x0 must remain to 0
                           {OP_ECALL, -1, -1, -1, 0, -1, 8}};

    Core c;
    RunResult r = run_prog(insts, (int)(sizeof(insts) / sizeof(insts[0])), &cfg, &c);
    CHECK(r.status == 0);
    CHECK(r.final_state.regs[0] == 0);
    CHECK(r.final_state.regs[1] == 10);
    CHECK(r.final_state.regs[2] == 3);
    CHECK(r.final_state.regs[3] == 13);
    CHECK(r.final_state.regs[4] == 7);
    CHECK(r.final_state.regs[5] == 5);
    CHECK(r.final_state.regs[6] == 12);
    CHECK(r.cycles > 0);

    core_free(&c);
}

static void test_memory_load_store(void) {
    Config cfg = config_default();
    Instruction insts[] = {{OP_ADDI, 1, 0, -1, 42, -1, 1}, // x1 = 42
                           {OP_SW, -1, 0, 1, 16, -1, 2},   // mem[16] = 42
                           {OP_LW, 2, 0, -1, 16, -1, 3},   // x2 = mem[16]
                           {OP_ECALL, -1, -1, -1, 0, -1, 4}};

    Core c;
    RunResult r = run_prog(insts, (int)(sizeof(insts) / sizeof(insts[0])), &cfg, &c);

    uint32_t mem_val = 0;
    CHECK(r.status == 0);
    CHECK(r.final_state.regs[2] == 42);
    CHECK(memory_read(c.memory, 16, &mem_val) == 0);
    CHECK(mem_val == 42u);

    core_free(&c);
}

static void test_sum_loop(void) {
    Config cfg = config_default();
    /* sum 1 + 2 + 3 + 4 + 5 = 15 */
    Instruction insts[] = {{OP_ADDI, 1, 0, -1, 0, -1, 1}, // 0: x1 = somma = 0
                           {OP_ADDI, 2, 0, -1, 1, -1, 2}, // 1: x2 = i = 1
                           {OP_ADDI, 3, 0, -1, 6, -1, 3}, // 2: x3 = limite = 6
                           {OP_ADD, 1, 1, 2, 0, -1, 4},   // 3: loop: x1 += x2
                           {OP_ADDI, 2, 2, -1, 1, -1, 5}, // 4: x2++
                           {OP_BLT, -1, 2, 3, 0, 3, 6},   // 5: if (x2 < x3) goto 3
                           {OP_ECALL, -1, -1, -1, 0, -1, 7}};

    Core c;
    RunResult r = run_prog(insts, (int)(sizeof(insts) / sizeof(insts[0])), &cfg, &c);

    CHECK(r.status == 0);
    CHECK(r.final_state.regs[1] == 15);
    CHECK(r.final_state.regs[2] == 6);

    core_free(&c);
}

static void test_raw_hazard_timing(void) {
    Config cfg = config_default();
    cfg.alu_latency = 1u;
    cfg.mem_hit_latency = 4u;

    /* lw takes 4 cycles; depends on x1 so it needs to wait */
    Instruction insts[] = {{OP_LW, 1, 0, -1, 0, -1, 1},   // ready a cycle 4
                           {OP_ADDI, 2, 1, -1, 5, -1, 2}, // ready at cycle 5
                           {OP_RDCYCLE, 3, -1, -1, 0, -1, 3},
                           {OP_ECALL, -1, -1, -1, 0, -1, 4}};

    Core c;
    RunResult r = run_prog(insts, (int)(sizeof(insts) / sizeof(insts[0])), &cfg, &c);

    CHECK(r.status == 0);
    CHECK(r.final_state.regs[2] == 5);
    CHECK(r.final_state.regs[3] >= 5);

    core_free(&c);
}

static void test_errors(void) {
    Config cfg = config_default();

    // OOB memory
    Instruction oob[] = {{OP_LW, 1, 0, -1, (int)MEM_DEFAULT_SIZE + 16, -1, 1}, {OP_ECALL, -1, -1, -1, 0, -1, 2}};
    Core c1;
    RunResult r1 = run_prog(oob, (int)(sizeof(oob) / sizeof(oob[0])), &cfg, &c1);
    CHECK(r1.status != 0);
    core_free(&c1);

    // infinite loop
    cfg.max_cycles = 50ul;
    Instruction loop[] = {{OP_JAL, 0, -1, -1, 0, 0, 1}};
    Core c2;
    RunResult r2 = run_prog(loop, 1, &cfg, &c2);
    CHECK(r2.status == -4);
    core_free(&c2);

    // OOB pc
    cfg.max_cycles = 100ul;
    Instruction no_ecall[] = {{OP_ADDI, 1, 0, -1, 1, -1, 1}};
    Core c3;
    RunResult r3 = run_prog(no_ecall, 1, &cfg, &c3);
    CHECK(r3.status == -5);
    core_free(&c3);
}

int main(void) {
    test_alu_and_x0();
    test_memory_load_store();
    test_sum_loop();
    test_raw_hazard_timing();
    test_errors();

    if (failures == 0)
        printf("test_core: OK\n");
    return failures;
}