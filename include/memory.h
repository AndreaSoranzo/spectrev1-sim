#ifndef MEMORY_H
#define MEMORY_H

#include <stddef.h>
#include <stdint.h>

#define MEM_DEFAULT_SIZE 65536u // 64 KiB

typedef struct {
    uint8_t *data;
    size_t size;
} Memory;

void memory_init(Memory *m, size_t size);
void memory_free(Memory *m);
void memory_reset(Memory *m);

int memory_read(const Memory *m, int addr, int *out);
int memory_write(Memory *m, int addr, int value);

#endif
