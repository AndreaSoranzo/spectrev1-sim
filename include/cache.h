#ifndef CACHE_H
#define CACHE_H

#include "config.h"
#include "memory.h"

/* Una linea tiene una copia dei dati, non solo il tag.
   Politica: write-through + write-allocate (scelta per semplicita',
   da dichiarare in relazione). */
typedef struct {
    int valid;
    int tag;
    int *data;      /* copia di line_size celle della memoria */
} CacheLine;

typedef struct {
    int lines;
    int line_size;
    int lat_hit;
    int lat_miss;
    CacheLine *table;
    Memory *mem;    /* riferimento al backing store, non posseduto */
} Cache;

void cache_init(Cache *c, const Config *cfg, Memory *mem);
void cache_free(Cache *c);

/* Lettura: hit -> prende il valore dalla linea in cache;
   miss -> copia l'intera linea da Memory, poi legge. Ritorna la latenza. */
int cache_read(Cache *c, int addr, int *out_value);

/* Scrittura: scrive sempre in Memory (write-through);
   se la linea e' presente o va allocata, aggiorna anche data[] (write-allocate).
   Ritorna la latenza. */
int cache_write(Cache *c, int addr, int value);

int  cache_probe(const Cache *c, int addr); /* 1 = presente, NON modifica lo stato */
void cache_flush(Cache *c, int addr);       /* toglie il blocco (non tocca Memory) */

#endif
