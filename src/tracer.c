#include "tracer.h"

void tracer_init(Tracer *t, int enabled)
{
    t->enabled = enabled;
    /* TODO */
}

void tracer_log(Tracer *t, long cycle, EventType ev, int arg)
{
    (void)t; (void)cycle; (void)ev; (void)arg;
    /* TODO: registra l'evento se enabled */
}

void tracer_dump(const Tracer *t)
{
    (void)t;
    /* TODO: stampa la timeline */
}

void tracer_free(Tracer *t)
{
    (void)t;
    /* TODO */
}
