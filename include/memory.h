#ifndef MEMORY_H
#define MEMORY_H

/* Backing store: la "verita'". Sempre coerente (si lavora write-through). */
typedef struct {
    int *data;
    int size;
} Memory;

void memory_init(Memory *m, int size);
void memory_free(Memory *m);

int  memory_read(const Memory *m, int addr);
void memory_write(Memory *m, int addr, int value);

#endif
