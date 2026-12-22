#ifndef CORE_H
#define CORE_H

#include "config.h"
#include "isa.h"
#include "memory.h"
#include "cache.h"
#include "predictor.h"
#include "tracer.h"

/* Stato ARCHITETTURALE: cio' che il programma "vede". Copiabile per il checkpoint. */
typedef struct {
    int regs[NUM_REGS];     /* regs[0] va tenuto a 0 */
    int pc;
} ArchState;

typedef struct {
    Config cfg;
    const Program *prog;

    ArchState arch;
    Memory memory;            /* backing store, sempre coerente */

    Cache cache;               /* stato MICROARCHITETTURALE, con dati dentro */
    Predictor predictor;       /* stato MICROARCHITETTURALE */
    Tracer tracer;

    long cycle;                /* tempo globale (t_fetch) */
    long reg_ready[NUM_REGS];  /* pronto[reg]: ciclo in cui il registro e' pronto */
    int halted;
} Core;

typedef struct {
    ArchState final_state;
    long cycles;
    long mispredictions;
} RunResult;

void core_init(Core *c, const Config *cfg, const Program *prog);
void core_free(Core *c);

RunResult core_run(Core *c);

#endif
