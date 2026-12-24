#ifndef ISA_H
#define ISA_H

#define NUM_REGS 32

typedef enum {
    /* ALU */
    OP_ADD,  // addition
    OP_SUB,  // subtraction
    OP_ADDI, // addition with immediate
    OP_ANDI, // and with and immediate
    OP_SLLI, // Shift Left Logical Immediate (<<)
    /* memory */
    OP_LW, // load
    OP_SW, // store
    /* branches */
    OP_BEQ, // ==
    OP_BNE, // !=
    OP_BLT, // <
    OP_BGE, // >
    OP_JAL, // jump without conditions and store the return address
    /* cache */
    OP_CBO_FLUSH, // cache buffer flush
    OP_RDCYCLE,   // cycle time of the longest instruction in pipeline
    /* system */
    OP_FENCE, // Spectre mitigation that will make sure that the operation before it will be visible to any operation
              // after it
    OP_ECALL  // system calls, i use this to stop program execution
} Opcode;

typedef struct {
    Opcode op;
    int rd, rs1, rs2;
    int imm;
    int br_target;
    int ist_line;
} Instruction;

typedef struct {
    Instruction *insts;
    int count;
} Program;

const char *isa_operand_form(Opcode op);
const char *isa_opcode_name(Opcode op);
int isa_opcode_from_name(const char *name, Opcode *out);

char isa_is_branch(Opcode op);

void program_free(Program *p);

#endif
