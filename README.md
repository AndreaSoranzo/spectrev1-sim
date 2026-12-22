# spectre-sim

Simulatore di CPU (ISA ispirata a RISC-V) con branch prediction (2-bit e correlating)
e speculazione, per studiare Spectre v1 e due contromisure.

## Struttura
- `include/`, `src/`: simulatore (isa, parser, cache, predictor, core, tracer)
- `programs/`: programmi assembly (vittima + attaccante, test)
- `tests/`: test unitari
- `experiments/`: script degli esperimenti
- `docs/`: descrizione del progetto e relazione

## Uso
    make
    ./build/spectre-sim programs/attack_v1.s
    make test
