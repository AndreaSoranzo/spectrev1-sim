#ifndef CONFIG_H
#define CONFIG_H

/* Parametri del simulatore: gli esperimenti cambiano solo questi. */

typedef enum {
    PRED_2BIT,
    PRED_CORRELATING
} PredictorType;

typedef enum {
    MITIGATION_NONE,
    MITIGATION_FENCE,
    MITIGATION_INDEX_MASK
} Mitigation;

typedef struct {
    /* cache */
    int cache_lines;        /* numero di linee */
    int line_size;          /* celle per linea */
    int lat_hit;
    int lat_miss;

    /* istruzioni */
    int lat_alu;

    /* speculazione */
    int window_size;        /* max istruzioni speculative in volo (ROB modellato) */
    int mispredict_penalty; /* cicli persi al rollback */
    int speculation_on;     /* 0 = CPU in ordine, 1 = speculativa */

    /* predittore */
    PredictorType predictor;
    int predictor_entries;  /* righe della tabella */
    int history_bits;       /* m, solo per il correlating */

    /* contromisura */
    Mitigation mitigation;

    /* memoria */
    int mem_size;           /* numero di celle */
} Config;

Config config_default(void);

#endif
