#include "core.h"
#include <stdlib.h>

/* TODO: funzioni di appoggio (static):
   - esecuzione di una singola istruzione (switch su opcode)
     LW  -> cache_read(&c->cache, addr, &valore)
     SW  -> cache_write(&c->cache, addr, valore)
   - scrittura registri: ignorare le scritture su x0
   - checkpoint_save / arch_rollback  (ripristina SOLO registri e pc,
     NON la cache e NON la memoria: qui vive la vulnerabilita')
   - gestione della branch: predizione, speculazione fino a risoluzione
     o a rob_window_size istruzioni, poi rollback se sbagliata
   - contromisure: fence (stop speculazione dopo la branch),
     index mask (gestita nel programma o nel core) */

void core_init(Core *c, const Config *cfg, const Program *prog) {
    c->cfg = *cfg;
    c->prog = prog;
    c->cycle = 0;
    c->halted = 0;
    memory_init(&c->memory, cfg->mem_size);
    cache_init(&c->cache, cfg, &c->memory);
    /* TODO: azzerare arch e reg_ready; init di predictor, tracer */
}

void core_free(Core *c) {
    cache_free(&c->cache);
    memory_free(&c->memory);
    /* TODO: liberare predictor, tracer */
}

RunResult core_run(Core *c) {
    RunResult r = {0};
    (void)c;
    /* TODO: ciclo principale fino a ecall */
    return r;
}
