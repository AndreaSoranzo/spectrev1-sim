#include "check.h"
#include "parser.h"
#include <stdio.h>

int main(void) {
    const char *tmp = "programs/test_parser.s";

    Program p;

    CHECK(parse_file(tmp, &p) == 0);
    CHECK(p.count == 9);
    CHECK(p.insts[0].op == OP_ADDI && p.insts[0].rd == 1 && p.insts[0].rs1 == 0 && p.insts[0].imm == 10);
    CHECK(p.insts[1].op == OP_LW && p.insts[1].rd == 2 && p.insts[1].rs1 == 1 && p.insts[1].imm == 0);
    CHECK(p.insts[2].op == OP_SW && p.insts[2].rs2 == 2 && p.insts[2].rs1 == 1 && p.insts[2].imm == 4);
    CHECK(p.insts[3].op == OP_BLT && p.insts[3].br_target == 6); /* forward ref -> end */
    CHECK(p.insts[4].op == OP_CBO_FLUSH && p.insts[4].rs1 == 1 && p.insts[4].imm == 0);
    CHECK(p.insts[5].op == OP_JAL && p.insts[5].br_target == 1); /* backward ref -> loop */
    CHECK(p.insts[6].op == OP_RDCYCLE && p.insts[6].rd == 3);
    CHECK(p.insts[7].op == OP_FENCE);
    CHECK(p.insts[8].op == OP_ECALL);

    program_free(&p);

    if (failures == 0)
        printf("test_parser: OK\n");
    return failures;
}
