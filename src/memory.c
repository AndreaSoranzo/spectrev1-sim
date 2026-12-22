#include "../include/memory.h"
#include <stdlib.h>

void memory_init(Memory *m, size_t size) {
    m->size = size;
    /* TODO: calloc di size interi */
    m->data = NULL;
}

void memory_free(Memory *m) {
    free(m->data);
    m->data = NULL;
}
void memory_reset(Memory *m) {
    free(m->data);
    m->data = NULL;
}

int memory_read(const Memory *m, int addr, int *out) {
    (void)m;
    (void)addr;
    (void)out;
    /* TODO: controllo bounds, ritorna m->data[addr] */
    return 0;
}

int memory_write(Memory *m, int addr, int value) {
    (void)m;
    (void)addr;
    (void)value;
    /* TODO: controllo bounds, m->data[addr] = value */
}
