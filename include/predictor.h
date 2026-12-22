#ifndef PREDICTOR_H
#define PREDICTOR_H

#include "config.h"

typedef struct {
    PredictorType type;
    int entries;
    int history_bits;       /* m: usato solo dal correlating */
    unsigned global_history;/* shift register delle ultime m branch (correlating) */
    /* TODO: tabella dei contatori (2-bit: 1 per riga; correlating: 2^m per riga) */
} Predictor;

void predictor_init(Predictor *p, const Config *cfg);
void predictor_free(Predictor *p);

int  predictor_predict(const Predictor *p, int pc);   /* 1 = taken */
void predictor_update(Predictor *p, int pc, int taken);

#endif
