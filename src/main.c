#include <stdio.h>
#include "config.h"
#include "parser.h"
#include "core.h"

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "uso: %s programma.s\n", argv[0]);
        return 1;
    }

    Program prog;
    if (parse_file(argv[1], &prog) != 0) {
        /* TODO: gestire l'errore di parsing */
    }

    Config cfg = config_default();
    Core core;
    core_init(&core, &cfg, &prog);

    /* TODO: preparare la memoria iniziale (array1, array1_size, segreto, array2) */

    RunResult res = core_run(&core);
    (void)res;
    /* TODO: stampare risultato (registro del segreto, cicli totali) */

    core_free(&core);
    program_free(&prog);
    return 0;
}
