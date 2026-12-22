#include "predictor.h"

/* Due implementazioni dietro la stessa interfaccia:
   - PRED_2BIT: tabella di contatori a 2 bit indicizzata dai bit bassi del PC
   - PRED_CORRELATING: (m, 2): la storia globale delle ultime m branch sceglie
     quale contatore usare dentro la riga indicata dal PC */

void predictor_init(Predictor *p, const Config *cfg)
{
    p->type = cfg->predictor;
    p->entries = cfg->predictor_entries;
    p->history_bits = cfg->history_bits;
    p->global_history = 0;
    /* TODO: allocare e inizializzare i contatori */
}

void predictor_free(Predictor *p)
{
    (void)p;
    /* TODO */
}

int predictor_predict(const Predictor *p, int pc)
{
    (void)p; (void)pc;
    /* TODO: switch su p->type */
    return 0;
}

void predictor_update(Predictor *p, int pc, int taken)
{
    (void)p; (void)pc; (void)taken;
    /* TODO: aggiorna il contatore (saturante); per il correlating
       aggiorna anche global_history */
}
