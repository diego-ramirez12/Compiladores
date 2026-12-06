#include "ir/ir_printer.h"

static int operand(FILE *f, IROperand o) {
    switch (o.kind) {
    case IR_LITERAL_INT: return fprintf(f, "%s", o.digits);
    case IR_LITERAL_BOOL: return fprintf(f, "%s", o.boolean ? "true" : "false");
    case IR_VARIABLE: return fprintf(f, "v%zu", o.id);
    case IR_TEMPORARY: return fprintf(f, "t%zu", o.id);
    }
    return -1;
}
static const char *operator_text(IROpcode op) {
    switch (op) {
    case IR_ADD: return "+"; case IR_SUB: return "-";
    case IR_MUL: return "*"; case IR_DIV: return "/";
    case IR_LT: return "<"; case IR_LE: return "<=";
    case IR_GT: return ">"; case IR_GE: return ">=";
    case IR_EQ: return "=="; case IR_NE: return "!=";
    default: return NULL;
    }
}
static int instruction(FILE *f, const IRInstruction *i) {
    const char *op = operator_text(i->op);
    if (i->op == IR_LABEL) return fprintf(f, "L%zu:\n", i->label) >= 0;
    if (i->op == IR_GOTO) return fprintf(f, "goto L%zu\n", i->label) >= 0;
    if (i->op == IR_IF_FALSE) {
        return fputs("ifFalse ", f) >= 0 && operand(f, i->left) >= 0 &&
               fprintf(f, " goto L%zu\n", i->label) >= 0;
    }
    if (i->op == IR_PRINT)
        return fputs("print ", f) >= 0 && operand(f, i->left) >= 0 && fputc('\n', f) != EOF;
    if (operand(f, i->destination) < 0 || fputs(" = ", f) < 0) return 0;
    if (i->op == IR_NEGATE && fputc('-', f) == EOF) return 0;
    if (operand(f, i->left) < 0) return 0;
    if (op && (fprintf(f, " %s ", op) < 0 || operand(f, i->right) < 0)) return 0;
    return fputc('\n', f) != EOF;
}
IRStatus ir_write(FILE *f, const IRProgram *p) {
    size_t k, j, count;
    if (!f || !p) return IR_INVALID;
    count = ir_instruction_count(p);
    /* Preflight references: no bytes written if a jump target is missing. */
    for (k = 0; k < count; ++k) {
        const IRInstruction *i = ir_instruction_at(p, k);
        if (i->op == IR_GOTO || i->op == IR_IF_FALSE) {
            int found = 0;
            for (j = 0; j < count; ++j) {
                const IRInstruction *candidate = ir_instruction_at(p, j);
                if (candidate->op == IR_LABEL && candidate->label == i->label) { found = 1; break; }
            }
            if (!found) return IR_INVALID;
        }
    }
    if (fputs(".variables\n", f) < 0) return IR_IO_ERROR;
    for (k = 0; k < ir_variable_count(p); ++k)
        if (fprintf(f, "v%zu %s\n", k, ir_variable_type(p, k) == IR_INT ? "int" : "bool") < 0)
            return IR_IO_ERROR;
    if (fputs(".code\n", f) < 0) return IR_IO_ERROR;
    for (k = 0; k < count; ++k)
        if (!instruction(f, ir_instruction_at(p, k))) return IR_IO_ERROR;
    return fflush(f) == 0 && !ferror(f) ? IR_OK : IR_IO_ERROR;
}
