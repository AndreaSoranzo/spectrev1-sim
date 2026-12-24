#ifndef MEMORY_H
#define MEMORY_H

#include <stddef.h>
#include <stdint.h>

#define MEM_DEFAULT_SIZE 65536u // 64 KiB

typedef struct {
    uint8_t *data;
    size_t size;
} Memory;

int memory_init(Memory **m, size_t size);
void memory_free(Memory *m);
void memory_reset(Memory *m);

// return 0 if ok 1 otherwise (OOB ar missalign)
int memory_read(const Memory *m, uint32_t addr, uint32_t *out);
int memory_write(Memory *m, uint32_t addr, uint32_t value);

#endif
