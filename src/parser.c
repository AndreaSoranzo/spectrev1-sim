#include "parser.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[MAX_LABEL_LEN];
    int pc;
} Label;

typedef struct {
    Label *items;
    int count;
    int limit;
} LabelTable;

typedef struct {
    char name[MAX_LABEL_LEN];
    int has_label;
} PendingTarget;

static void trim(char *str) {
    char *begin = str;
    while (*begin && isspace((unsigned char)*begin)) // trim begin
        begin++;

    if (begin != str)
        memmove(str, begin, strlen(begin) + 1);

    size_t end = strlen(str);
    while (end > 0 && isspace((unsigned char)str[end - 1])) // trim end
        end--;

    str[end] = '\0';
}

static void strip_comment(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '#') {
            str[i] = '\0'; // end immediatly
            break;
        }
    }
}

static int parse_reg(const char *token, int *out) {
    if (!token || token[0] != 'x' || token[1] == '\0')
        return -1;
    char *end = NULL;
    long reg = strtol(token + 1, &end, 10);         // convert to reg number
    if (*end != '\0' || reg < 0 || reg >= NUM_REGS) // test reg validity
        return -1;
    *out = (int)reg;
    return 0;
}

static int parse_imm(const char *token, int *out) {
    if (!token || token[0] == '\0')
        return -1;
    char *end = NULL;
    long v = strtol(token, &end, 0); // base 0 to auto convert
    if (*end != '\0')
        return -1;
    *out = (int)v;
    return 0;
}

static int parse_mem_access(const char *token, int *imm, int *rs1) { // for lw/sw
    const char *left_p = strchr(token, '(');
    const char *right_p = strchr(token, ')');
    if (!left_p || !right_p || right_p <= left_p || right_p[1] != '\0')
        return -1;

    char imm_buf[32];
    char reg_buf[16];
    size_t imm_len = (size_t)(left_p - token); // immediate is before the (reg)
    size_t reg_len = (size_t)(right_p - left_p - 1);
    if (imm_len >= sizeof(imm_buf) || reg_len >= sizeof(reg_buf))
        return -1;

    memcpy(imm_buf, token, imm_len);
    imm_buf[imm_len] = '\0';
    trim(imm_buf);

    memcpy(reg_buf, left_p + 1, reg_len);
    reg_buf[reg_len] = '\0';
    trim(reg_buf);

    if (imm_len == 0 || imm_buf[0] == '\0') {
        *imm = 0;
    } else if (parse_imm(imm_buf, imm) != 0) {
        return -1;
    }
    return parse_reg(reg_buf, rs1);
}

static int label_add(LabelTable *table, const char *name, int pc) {
    for (int i = 0; i < table->count; i++) {
        if (strcmp(table->items[i].name, name) == 0) // duplicate entry
            return -1;
    }

    if (table->count == table->limit) {
        int new_limit = (table->limit == 0) ? 16 : table->limit * 2;
        // expand like arraylist
        Label *tmp = realloc(table->items, (size_t)new_limit * sizeof(Label));
        if (!tmp)
            return -1;
        table->items = tmp;
        table->limit = new_limit;
    }
    strncpy(table->items[table->count].name, name, MAX_LABEL_LEN - 1); // insert the new lable
    table->items[table->count].name[MAX_LABEL_LEN - 1] = '\0';
    table->items[table->count].pc = pc;
    table->count++;
    return 0;
}

static int label_get_pc(const LabelTable *table, const char *name) {
    for (int i = 0; i < table->count; i++) {
        if (strcmp(table->items[i].name, name) == 0)
            return table->items[i].pc;
    }
    return -1;
}

static int split_tokens(char *line, char *tokens[], int max_tokens) {
    int token_count = 0;
    char *line_tokens = strtok(line, " \t,\r\n"); // split on spaces, tabs, col, commas and newlines
    while (line_tokens && token_count < max_tokens) {
        tokens[token_count++] = line_tokens;
        line_tokens = strtok(NULL, " \t,\r\n"); // use static pointer to split the next token
    }
    return token_count;
}

static int abort_parse(FILE *f, LabelTable *table, PendingTarget *pending, Program *out) {
    if (f)
        fclose(f);
    free(table->items);
    free(pending);
    program_free(out);
    return -1;
}

int parse_file(const char *path, Program *out) {
    (void)path;
    out->insts = NULL;
    out->count = 0;

    if (!path || !out)
        return -1;

    FILE *f = fopen(path, "r");
    if (!f) {
        fprintf(stderr, "parser: could not open '%s'\n", path);
        return -1;
    }

    LabelTable labels = {0};
    PendingTarget *pending_list = NULL;
    int cap = 0;
    int line_no = 0;
    char line_buf[256];

    while (fgets(line_buf, sizeof(line_buf), f)) {
        line_no++;
        strip_comment(line_buf);
        trim(line_buf);

        if (line_buf[0] == '\0') // the line is not a part of the running program
            continue;

        char *colon = strchr(line_buf, ':');
        if (colon) {
            *colon = '\0';
            // extract the lable
            char label_name[MAX_LABEL_LEN];
            strncpy(label_name, line_buf, MAX_LABEL_LEN - 1);
            label_name[MAX_LABEL_LEN - 1] = '\0';
            trim(label_name);

            if (label_name[0] == '\0' || label_add(&labels, label_name, out->count) != 0) {
                fprintf(stderr, "%s:%d: not valid or duplicated lable '%s'\n", path, line_no, label_name);
                return abort_parse(f, &labels, pending_list, out);
            }
            char *rest = colon + 1;
            trim(rest);
            if (rest[0] == '\0')
                continue;
            memmove(line_buf, rest, strlen(rest) + 1); // clear the lable and continue with the same line
        }

        char *tokens[6];
        int token_no = split_tokens(line_buf, tokens, 6);
        if (token_no == 0)
            continue;

        // get op code
        Opcode op;
        if (isa_opcode_from_name(tokens[0], &op) != 0) {
            fprintf(stderr, "%s:%d: unknown opcode '%s'\n", path, line_no, tokens[0]);
            return abort_parse(f, &labels, pending_list, out);
        }

        // check if the operand cound are enough
        const char *form = isa_operand_form(op);
        int expected = (int)strlen(form);
        if (token_no - 1 != expected) {
            fprintf(stderr, "%s:%d: '%s' is expecting %d operands (%s) but found %d\n", path, line_no, tokens[0],
                    expected, form, token_no - 1);
            return abort_parse(f, &labels, pending_list, out);
        }

        Instruction ins = {op, -1, -1, -1, 0, -1, line_no};
        PendingTarget pending = {"", 0};

        if (strcmp(form, "RRR") == 0) {
            if (parse_reg(tokens[1], &ins.rd) != 0 || parse_reg(tokens[2], &ins.rs1) != 0 ||
                parse_reg(tokens[3], &ins.rs2) != 0) {
                fprintf(stderr, "%s:%d: not valid registers for '%s'\n", path, line_no, tokens[0]);
                return abort_parse(f, &labels, pending_list, out);
            }
        } else if (strcmp(form, "RRI") == 0) {
            if (parse_reg(tokens[1], &ins.rd) != 0 || parse_reg(tokens[2], &ins.rs1) != 0 ||
                parse_imm(tokens[3], &ins.imm) != 0) {
                fprintf(stderr, "%s:%d: not valid operands for '%s'\n", path, line_no, tokens[0]);
                return abort_parse(f, &labels, pending_list, out);
            }
        } else if (strcmp(form, "RM") == 0) {
            int *first_reg = (op == OP_SW) ? &ins.rs2 : &ins.rd;
            if (parse_reg(tokens[1], first_reg) != 0 || parse_mem_access(tokens[2], &ins.imm, &ins.rs1) != 0) {
                fprintf(stderr, "%s:%d: not valid operands for '%s'\n", path, line_no, tokens[0]);
                return abort_parse(f, &labels, pending_list, out);
            }
        } else if (strcmp(form, "RRL") == 0) {
            if (parse_reg(tokens[1], &ins.rs1) != 0 || parse_reg(tokens[2], &ins.rs2) != 0) {
                fprintf(stderr, "%s:%d: not valid registers for '%s'\n", path, line_no, tokens[0]);
                return abort_parse(f, &labels, pending_list, out);
            }

            strncpy(pending.name, tokens[3], MAX_LABEL_LEN - 1);
            pending.has_label = 1;
        } else if (strcmp(form, "RL") == 0) {
            if (parse_reg(tokens[1], &ins.rd) != 0) {
                fprintf(stderr, "%s:%d: not valid register for '%s'\n", path, line_no, tokens[0]);
                return abort_parse(f, &labels, pending_list, out);
            }
            strncpy(pending.name, tokens[2], MAX_LABEL_LEN - 1);
            pending.has_label = 1;
        } else if (strcmp(form, "M") == 0) {
            if (parse_mem_access(tokens[1], &ins.imm, &ins.rs1) != 0) {
                fprintf(stderr, "%s:%d: not valid register for '%s'\n", path, line_no, tokens[0]);
                return abort_parse(f, &labels, pending_list, out);
            }
        } else if (strcmp(form, "R") == 0) {
            if (parse_reg(tokens[1], &ins.rd) != 0) {
                fprintf(stderr, "%s:%d: not valid register for '%s'\n", path, line_no, tokens[0]);
                return abort_parse(f, &labels, pending_list, out);
            }
        }

        if (out->count == cap) {
            int new_cap = (cap == 0) ? 32 : cap * 2;
            Instruction *new_istructions = realloc(out->insts, (size_t)new_cap * sizeof(Instruction));
            PendingTarget *new_pending = realloc(pending_list, (size_t)new_cap * sizeof(PendingTarget));
            if (!new_istructions || !new_pending) {
                free(new_istructions ? new_istructions : out->insts);
                free(new_pending ? new_pending : pending_list);
                out->insts = NULL;
                pending_list = NULL;
                return abort_parse(f, &labels, pending_list, out);
            }
            out->insts = new_istructions;
            pending_list = new_pending;
            cap = new_cap;
        }

        out->insts[out->count] = ins;
        pending_list[out->count] = pending;
        out->count++;
    }

    fclose(f);
    f = NULL;

    // label resolution
    for (int i = 0; i < out->count; i++) {
        if (!pending_list[i].has_label)
            continue;
        int pc = label_get_pc(&labels, pending_list[i].name);
        if (pc < 0) {
            // allow to put a numeric index
            if (parse_imm(pending_list[i].name, &pc) != 0 || pc < 0 || pc >= out->count) {
                fprintf(stderr, "%s:%d: undefined lable '%s'\n", path, out->insts[i].ist_line, pending_list[i].name);
                return abort_parse(f, &labels, pending_list, out);
            }
        }
        out->insts[i].br_target = pc;
    }
    free(labels.items);
    free(pending_list);
    return 0;
}
