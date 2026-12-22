#ifndef TRACER_H
#define TRACER_H

typedef enum {
    EV_BRANCH_PREDICTED,
    EV_SPECULATION_START,
    EV_SPECULATIVE_LOAD,
    EV_ROLLBACK,
    EV_CACHE_HIT,
    EV_CACHE_MISS
} EventType;

typedef struct {
    int enabled;
    /* TODO: buffer degli eventi o FILE* */
} Tracer;

void tracer_init(Tracer *t, int enabled);
void tracer_log(Tracer *t, long cycle, EventType ev, int arg);
void tracer_dump(const Tracer *t);
void tracer_free(Tracer *t);

#endif
