#include "cache.h"
#include <stdlib.h>

void cache_init(Cache *c, const Config *cfg, Memory *mem)
{
    c->lines = cfg->cache_lines;
    c->line_size = cfg->line_size;
    c->lat_hit = cfg->lat_hit;
    c->lat_miss = cfg->lat_miss;
    c->mem = mem;
    c->table = NULL;
    /* TODO: allocare c->table (c->lines elementi), e per ognuno
       un buffer data[] di line_size interi, valid = 0 */
}

void cache_free(Cache *c)
{
    (void)c;
    /* TODO: liberare data[] di ogni linea, poi c->table */
}

int cache_read(Cache *c, int addr, int *out_value)
{
    (void)c; (void)addr; (void)out_value;
    /* TODO:
       blocco = addr / line_size; indice = blocco % lines; tag = blocco / lines
       hit: *out_value = table[indice].data[addr % line_size]; ritorna lat_hit
       miss: copia la linea da mem (line_size letture di memory_read),
             aggiorna valid/tag, poi come hit; ritorna lat_miss */
    return 0;
}

int cache_write(Cache *c, int addr, int value)
{
    (void)c; (void)addr; (void)value;
    /* TODO: memory_write(c->mem, addr, value) sempre (write-through);
       poi, come cache_read, allinea/alloca la linea e aggiorna data[]
       alla posizione giusta (write-allocate); ritorna la latenza
       (hit se la linea era gia' presente, miss se e' stata allocata ora) */
    return 0;
}

int cache_probe(const Cache *c, int addr)
{
    (void)c; (void)addr;
    /* TODO: stesso calcolo di indice/tag, solo lettura di valid/tag */
    return 0;
}

void cache_flush(Cache *c, int addr)
{
    (void)c; (void)addr;
    /* TODO: valid = 0 sulla linea corrispondente (Memory resta intatta) */
}
