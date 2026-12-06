#ifndef MINIC_SUPPORT_IR_H
#define MINIC_SUPPORT_IR_H

#include <stddef.h>

/* Independent of the team's AST and Type enums. Map types explicitly. */
typedef enum { IR_INT, IR_BOOL } IRType;
typedef enum { IR_LITERAL_INT, IR_LITERAL_BOOL, IR_VARIABLE, IR_TEMPORARY } IROperandKind;
typedef struct {
    IROperandKind kind;
    size_t id;
    const char *digits; /* borrowed until ir_emit; copied by successful emit */
    int boolean;
} IROperand;

typedef enum {
    IR_COPY, IR_NEGATE, IR_ADD, IR_SUB, IR_MUL, IR_DIV,
    IR_LT, IR_LE, IR_GT, IR_GE, IR_EQ, IR_NE,
    IR_LABEL, IR_GOTO, IR_IF_FALSE, IR_PRINT
} IROpcode;
typedef struct {
    IROpcode op;
    IROperand destination, left, right;
    size_t label;
} IRInstruction;
typedef enum { IR_OK, IR_NO_MEMORY, IR_INVALID, IR_IO_ERROR } IRStatus;
typedef struct IRProgram IRProgram;

/* Returned literal operands do not allocate. Nonempty ASCII digits only.
   IDs must be obtained from this same program. */
IROperand ir_integer(const char *digits);
IROperand ir_boolean(int value);
IROperand ir_variable(size_t id);
IROperand ir_temporary(size_t id);

IRProgram *ir_create(void);
void ir_destroy(IRProgram *program); /* NULL accepted */
IRStatus ir_add_variable(IRProgram *program, IRType type, size_t *id);
IRStatus ir_new_temporary(IRProgram *program, IRType type, size_t *id);
IRStatus ir_new_label(IRProgram *program, size_t *id);

/* Transactional: on failure, no instruction is appended.
   Zero-initialize instruction; use fields as documented in README.
   Validate operand registration and types, but not AST semantics or control flow. */
IRStatus ir_emit(IRProgram *program, IRInstruction instruction);

/* Read-only borrowed views: valid until mutation/destruction of the program. */
size_t ir_variable_count(const IRProgram *program);
IRType ir_variable_type(const IRProgram *program, size_t id);
size_t ir_instruction_count(const IRProgram *program);
const IRInstruction *ir_instruction_at(const IRProgram *program, size_t index);
const char *ir_status_message(IRStatus status);

#endif
