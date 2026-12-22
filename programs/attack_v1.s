# Spectre v1: vittima + attaccante (sintassi ispirata a RISC-V).
# TODO: scrivere a mano, poi ricavare dall'uso reale il sottoinsieme dell'ISA.

# --- Fase A: training (chiamate alla vittima con x valido)
# --- Fase B: cbo.flush di array2 e di array1_size
# --- Fase C: colpo con x malevolo
# --- Fase D: misura con rdcycle su ogni array2[i * LINEA]
# --- Risultato nel registro scelto (es. x10)
        ecall
