#include "memory.h"
#include <stdlib.h>
#include <string.h>

int memory_init(Memory **m, size_t size) {
    if (!m || size == 0)
        return -1;

    Memory *mem = calloc(1, sizeof(Memory));
    if (!mem)
        return -1;

    mem->data = calloc(size, 1);
    if (!mem->data) {
        free(mem);
        return -1;
    }

    mem->size = size;
    *m = mem;
    return 0;
}

void memory_free(Memory *m) {
    if (!m)
        return;
    free(m->data);
    m->data = NULL;
    m->size = 0;
}
void memory_reset(Memory *m) { // all back to 0
    if (m && m->data) {
        memset(m->data, 0, m->size);
    }
}

int memory_read(const Memory *m, uint32_t addr, uint32_t *out) {
    if (!m || !m->data || !out)
        return -1;

    if ((size_t)addr + sizeof(int32_t) > m->size) // test if it is a legal address for reading a word (4 byte)
        return -1;

    // put together the word from the least sig to the most sig
    uint32_t val = (uint32_t)m->data[addr] | ((uint32_t)m->data[addr + 1] << 8) | ((uint32_t)m->data[addr + 2] << 16) |
                   ((uint32_t)m->data[addr + 3] << 24);
    *out = (int32_t)val;
    return 0;
}

int memory_write(Memory *m, uint32_t addr, uint32_t value) {
    if (!m || !m->data)
        return -1;

    if ((size_t)addr + sizeof(int32_t) > m->size)
        return -1;

    uint32_t word = (uint32_t)value;
    m->data[addr] = (uint8_t)(word & 0xFFu); // save the least sig bit first, and consume them
    m->data[addr + 1] = (uint8_t)((word >> 8) & 0xFFu);
    m->data[addr + 2] = (uint8_t)((word >> 16) & 0xFFu);
    m->data[addr + 3] = (uint8_t)((word >> 24) & 0xFFu);
    return 0;
}
