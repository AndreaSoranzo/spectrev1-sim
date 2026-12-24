#ifndef CORE_H
#define CORE_H

#include "config.h"
#include "isa.h"
#include "memory.h"
#include <stdint.h>

typedef struct {
    int32_t regs[NUM_REGS]; // reg[0] will be always 0 since is an RISC-V arch decision
    /* Keeping reg[0] to 0 allows:
        - base adress
        - load constnt or copy register with add/addi
        - cmp with 0
        - ignore a result because reg[0] is forced to 0
    */
    int pc;
} ArchState;

typedef struct {
    const Config *cfg;
    const Program *prog;

    ArchState arch;
    Memory *memory;

    int64_t cycle;               // current clock cycle
    int64_t reg_ready[NUM_REGS]; // clock cycle of when reg is ready
    int halted;
    int error;
    /*
        - -1 => error
        - -2 => memory OOB error
        - -3 => unknown opcode
        - -4 => infinite cycles
        - -5 => OOB pc
    */
} Core;

typedef struct {
    ArchState final_state;
    long cycles;
    int status;
} RunResult;

void core_init(Core *c, const Config *cfg, const Program *prog);
void core_free(Core *c);

RunResult core_run(Core *c);

#endif
