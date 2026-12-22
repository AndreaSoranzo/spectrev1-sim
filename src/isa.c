#include "isa.h"
#include <stdlib.h>
#include <string.h>

typedef struct {
    Opcode op;
    const char *name;
    const char *form;
} IsaEntry;

/* Legend:
    R = register,
    I = immediate value,
    M = immediate register,
    L = lable.
 */
static const IsaEntry ISA_TABLE[] = {
    {OP_ADD, "add", "RRR"},           {OP_SUB, "sub", "RRR"},       {OP_ADDI, "addi", "RRI"}, {OP_ANDI, "andi", "RRI"},
    {OP_SLLI, "slli", "RRI"},         {OP_LW, "lw", "RM"},          {OP_SW, "sw", "RM"},      {OP_BEQ, "beq", "RRL"},
    {OP_BNE, "bne", "RRL"},           {OP_BLT, "blt", "RRL"},       {OP_BGE, "bge", "RRL"},   {OP_JAL, "jal", "RL"},
    {OP_CBO_FLUSH, "cbo.flush", "M"}, {OP_RDCYCLE, "rdcycle", "R"}, {OP_FENCE, "fence", ""},  {OP_ECALL, "ecall", ""},
};

#define ISA_TABLE_LEN (sizeof(ISA_TABLE) / sizeof(ISA_TABLE[0]))

const char *isa_operand_form(Opcode op) {
    for (size_t i = 0; i < ISA_TABLE_LEN; i++) {
        if (ISA_TABLE[i].op == op)
            return ISA_TABLE[i].form;
    }
    return "";
}

const char *isa_opcode_name(Opcode op) {
    for (size_t i = 0; i < ISA_TABLE_LEN; i++) {
        if (ISA_TABLE[i].op == op)
            return ISA_TABLE[i].name;
    }
    return "invalid";
}

int isa_opcode_from_name(const char *name, Opcode *out) {
    if (!name || !out)
        return -1;
    for (size_t i = 0; i < ISA_TABLE_LEN; i++) {
        if (strcmp(ISA_TABLE[i].name, name) == 0) {
            *out = ISA_TABLE[i].op;
            return 0;
        }
    }
    return -1;
}

char isa_is_branch(Opcode op) { return op == OP_BEQ || op == OP_BNE || op == OP_BLT || op == OP_BGE; }

void program_free(Program *p) {
    if (!p) {
        return;
    }

    free(p->insts);
    p->insts = NULL;
    p->count = 0;
}
