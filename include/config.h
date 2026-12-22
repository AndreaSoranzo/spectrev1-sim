#ifndef CONFIG_H
#define CONFIG_H

typedef enum { PRED_2BIT, PRED_CORRELATING } PredictorType;

typedef enum { MITIGATION_NONE, MITIGATION_FENCE, MITIGATION_INDEX_MASK } Mitigation;

typedef struct {
    /* cache */
    unsigned int cache_lines;
    unsigned int line_size;
    unsigned int lat_hit;
    unsigned int lat_miss;

    /* latencies */
    unsigned int alu_latency;
    unsigned int mem_hit_latency;
    unsigned int mem_miss_latency;

    /* speculation */
    unsigned int rob_window_size;
    unsigned int mispredict_penalty;
    int speculation_on;

    /* predictor */
    PredictorType predictor;
    unsigned int predictor_entries;
    int history_bits;

    /* contromisura */
    Mitigation mitigation;

    unsigned long max_cycles; // this is useful to stop program if it loops

} Config;

Config config_default(void);

#endif
