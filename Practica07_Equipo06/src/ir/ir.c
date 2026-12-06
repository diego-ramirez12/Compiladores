#include "ir/ir.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

struct IRProgram {
    IRType *variables, *temporaries;
    size_t variable_count, variable_capacity;
    size_t temporary_count, temporary_capacity;
    size_t label_count;
    IRInstruction *code;
    size_t count, capacity;
};

IROperand ir_integer(const char *s) {
    IROperand x = {0}; x.kind = IR_LITERAL_INT; x.digits = s; return x;
}
IROperand ir_boolean(int b) {
    IROperand x = {0}; x.kind = IR_LITERAL_BOOL; x.boolean = b != 0; return x;
}
IROperand ir_variable(size_t id) {
    IROperand x = {0}; x.kind = IR_VARIABLE; x.id = id; return x;
}
IROperand ir_temporary(size_t id) {
    IROperand x = {0}; x.kind = IR_TEMPORARY; x.id = id; return x;
}

static int valid_type(IRType t) { return t == IR_INT || t == IR_BOOL; }

/* Return through an actual void* object; no cast of T** to void**. */
static IRStatus reserve(void *old, size_t *capacity, size_t need,
                        size_t element_size, void **result) {
    size_t n;
    void *next;
    *result = old;
    if (need <= *capacity) return IR_OK;
    n = *capacity ? *capacity : 8;
    while (n < need) {
        if (n > SIZE_MAX / 2) { n = need; break; }
        n *= 2;
    }
    if (n > SIZE_MAX / element_size) return IR_NO_MEMORY;
    next = realloc(old, n * element_size);
    if (!next) return IR_NO_MEMORY;
    *capacity = n;
    *result = next;
    return IR_OK;
}
IRProgram *ir_create(void) { return calloc(1, sizeof(IRProgram)); }

static void release_operand(IROperand o) {
    if (o.kind == IR_LITERAL_INT) free((void *)o.digits);
}
static int has_destination(IROpcode op) {
    return op >= IR_COPY && op <= IR_NE;
}
static int has_left(IROpcode op) {
    return has_destination(op) || op == IR_IF_FALSE || op == IR_PRINT;
}
static int has_right(IROpcode op) { return op >= IR_ADD && op <= IR_NE; }
static void release_instruction(IRInstruction i) {
    if (has_left(i.op)) release_operand(i.left);
    if (has_right(i.op)) release_operand(i.right);
}
void ir_destroy(IRProgram *p) {
    size_t i;
    if (!p) return;
    for (i = 0; i < p->count; ++i) release_instruction(p->code[i]);
    free(p->code); free(p->variables); free(p->temporaries); free(p);
}
static IRStatus add_type(IRType **data, size_t *count, size_t *capacity,
                         IRType type, size_t *id) {
    void *next;
    IRStatus status;
    if (!id || !valid_type(type)) return IR_INVALID;
    if (*count == SIZE_MAX) return IR_NO_MEMORY;
    status = reserve(*data, capacity, *count + 1, sizeof(**data), &next);
    if (status != IR_OK) return status;
    *data = next;
    (*data)[*count] = type;
    *id = (*count)++;
    return IR_OK;
}
IRStatus ir_add_variable(IRProgram *p, IRType t, size_t *id) {
    if (!p) return IR_INVALID;
    return add_type(&p->variables, &p->variable_count, &p->variable_capacity, t, id);
}
IRStatus ir_new_temporary(IRProgram *p, IRType t, size_t *id) {
    if (!p) return IR_INVALID;
    return add_type(&p->temporaries, &p->temporary_count, &p->temporary_capacity, t, id);
}
IRStatus ir_new_label(IRProgram *p, size_t *id) {
    if (!p || !id) return IR_INVALID;
    if (p->label_count == SIZE_MAX) return IR_NO_MEMORY;
    *id = p->label_count++;
    return IR_OK;
}
static int operand_type(const IRProgram *p, IROperand o, IRType *type) {
    const unsigned char *s;
    switch (o.kind) {
    case IR_LITERAL_INT:
        if (!o.digits || !*o.digits) return 0;
        for (s = (const unsigned char *)o.digits; *s; ++s)
            if (*s < '0' || *s > '9') return 0;
        *type = IR_INT; return 1;
    case IR_LITERAL_BOOL:
        if (o.boolean != 0 && o.boolean != 1) return 0;
        *type = IR_BOOL; return 1;
    case IR_VARIABLE:
        if (o.id >= p->variable_count) return 0;
        *type = p->variables[o.id]; return 1;
    case IR_TEMPORARY:
        if (o.id >= p->temporary_count) return 0;
        *type = p->temporaries[o.id]; return 1;
    }
    return 0;
}
static int validate(const IRProgram *p, IRInstruction i) {
    IRType dest = IR_INT, left = IR_INT, right = IR_INT;
    size_t k;
    if (i.op < IR_COPY || i.op > IR_PRINT) return 0;
    if (has_destination(i.op) &&
        ((i.destination.kind != IR_VARIABLE && i.destination.kind != IR_TEMPORARY) ||
         !operand_type(p, i.destination, &dest))) return 0;
    if (has_left(i.op) && !operand_type(p, i.left, &left)) return 0;
    if (has_right(i.op) && !operand_type(p, i.right, &right)) return 0;
    if (i.op == IR_COPY) return dest == left;
    if (i.op == IR_NEGATE) return dest == IR_INT && left == IR_INT;
    if (i.op >= IR_ADD && i.op <= IR_DIV)
        return dest == IR_INT && left == IR_INT && right == IR_INT;
    if (i.op >= IR_LT && i.op <= IR_GE)
        return dest == IR_BOOL && left == IR_INT && right == IR_INT;
    if (i.op == IR_EQ || i.op == IR_NE) return dest == IR_BOOL && left == right;
    if (i.op == IR_IF_FALSE && left != IR_BOOL) return 0;
    if (i.op == IR_LABEL || i.op == IR_GOTO || i.op == IR_IF_FALSE) {
        if (i.label >= p->label_count) return 0;
        if (i.op == IR_LABEL)
            for (k = 0; k < p->count; ++k)
                if (p->code[k].op == IR_LABEL && p->code[k].label == i.label) return 0;
    }
    return 1;
}
static IRStatus clone_operand(IROperand source, IROperand *dest) {
    size_t length;
    char *copy;
    *dest = source;
    if (source.kind != IR_LITERAL_INT) return IR_OK;
    dest->digits = NULL;
    length = strlen(source.digits);
    if (length == SIZE_MAX) return IR_NO_MEMORY;
    copy = malloc(length + 1);
    if (!copy) return IR_NO_MEMORY;
    memcpy(copy, source.digits, length + 1);
    dest->digits = copy;
    return IR_OK;
}
IRStatus ir_emit(IRProgram *p, IRInstruction instruction) {
    IRInstruction copy = instruction;
    IRStatus status;
    void *next;
    if (!p || !validate(p, instruction)) return IR_INVALID;
    if (p->count == SIZE_MAX) return IR_NO_MEMORY;
    /* Clear borrowed strings before any cleanup path. */
    copy.left.digits = NULL; copy.right.digits = NULL;
    if (has_left(copy.op)) {
        status = clone_operand(instruction.left, &copy.left);
        if (status != IR_OK) return status;
    }
    if (has_right(copy.op)) {
        status = clone_operand(instruction.right, &copy.right);
        if (status != IR_OK) { release_instruction(copy); return status; }
    }
    status = reserve(p->code, &p->capacity, p->count + 1, sizeof(*p->code), &next);
    if (status != IR_OK) { release_instruction(copy); return status; }
    p->code = next;
    p->code[p->count++] = copy;
    return IR_OK;
}
size_t ir_variable_count(const IRProgram *p) { return p ? p->variable_count : 0; }
IRType ir_variable_type(const IRProgram *p, size_t id) {
    /* Precondition: p != NULL and id < ir_variable_count(p). */
    return p->variables[id];
}
size_t ir_instruction_count(const IRProgram *p) { return p ? p->count : 0; }
const IRInstruction *ir_instruction_at(const IRProgram *p, size_t i) {
    return p && i < p->count ? &p->code[i] : NULL;
}
const char *ir_status_message(IRStatus s) {
    switch (s) {
    case IR_OK: return "sin error";
    case IR_NO_MEMORY: return "memoria insuficiente";
    case IR_INVALID: return "uso inconsistente de la API de IR";
    case IR_IO_ERROR: return "fallo de escritura";
    }
    return "estado desconocido";
}
