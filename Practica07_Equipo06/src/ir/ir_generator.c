#include "ir/ir_generator.h"
#include "semantic/symbol_table.h"
#include <stdint.h>

typedef struct {
    IRProgram *program;
    SymbolTable symbols;
} IRGenerator;
static IRStatus generate_statement(
    IRGenerator *generator,
    const ASTNode *node
);
static IRStatus generate_expression(
    IRGenerator *generator,
    const ASTNode *node,
    IROperand *result
);

static IRStatus emit_label(
    IRGenerator *generator,
    size_t label
);

static IRStatus emit_goto(
    IRGenerator *generator,
    size_t label
);

static IRStatus emit_if_false(
    IRGenerator *generator,
    IROperand condition,
    size_t label
);
static IRStatus generate_logical(
    IRGenerator *generator,
    const ASTNode *node,
    IROperand *result
)
{
    BinaryOperator op = node->data.binary.operator;

    if (op != OP_AND && op != OP_OR)
        return IR_INVALID;

    IROperand left;

    IRStatus status = generate_expression(
        generator,
        node->data.binary.left,
        &left
    );

    if (status != IR_OK)
        return status;

    size_t id;

    status = ir_new_temporary(
        generator->program,
        IR_BOOL,
        &id
    );

    if (status != IR_OK)
        return status;

    IROperand temporary = ir_temporary(id);

    IRInstruction instruction = {0};

    instruction.op = IR_COPY;
    instruction.destination = temporary;
    instruction.left = left;

    status = ir_emit(
        generator->program,
        instruction
    );

    if (status != IR_OK)
        return status;

    size_t right_label;
    size_t end_label;

    if (op == OP_OR) {
        status = ir_new_label(
            generator->program,
            &right_label
        );

        if (status != IR_OK)
            return status;
    }

    status = ir_new_label(
        generator->program,
        &end_label
    );

    if (status != IR_OK)
        return status;

    if (op == OP_AND) {
        status = emit_if_false(
            generator,
            temporary,
            end_label
        );

        if (status != IR_OK)
            return status;
    } else {
        status = emit_if_false(
            generator,
            temporary,
            right_label
        );

        if (status != IR_OK)
            return status;

        status = emit_goto(
            generator,
            end_label
        );

        if (status != IR_OK)
            return status;

        status = emit_label(
            generator,
            right_label
        );

        if (status != IR_OK)
            return status;
    }

    IROperand right;

    status = generate_expression(
        generator,
        node->data.binary.right,
        &right
    );

    if (status != IR_OK)
        return status;

    instruction.left = right;

    status = ir_emit(
        generator->program,
        instruction
    );

    if (status != IR_OK)
        return status;

    status = emit_label(
        generator,
        end_label
    );

    if (status != IR_OK)
        return status;

    *result = temporary;

    return IR_OK;
}

static IRStatus generate_binary(
    IRGenerator *generator,
    const ASTNode *node,
    IROperand *result
)
{
    IROpcode opcode;
    IRType type;

    switch (node->data.binary.operator) {
        case OP_ADD:
            opcode = IR_ADD;
            type = IR_INT;
            break;

        case OP_SUBTRACT:
            opcode = IR_SUB;
            type = IR_INT;
            break;

        case OP_MULTIPLY:
            opcode = IR_MUL;
            type = IR_INT;
            break;

        case OP_DIVIDE:
            opcode = IR_DIV;
            type = IR_INT;
            break;

        case OP_LESS:
            opcode = IR_LT;
            type = IR_BOOL;
            break;

        case OP_LESS_EQUAL:
            opcode = IR_LE;
            type = IR_BOOL;
            break;

        case OP_GREATER:
            opcode = IR_GT;
            type = IR_BOOL;
            break;

        case OP_GREATER_EQUAL:
            opcode = IR_GE;
            type = IR_BOOL;
            break;

        case OP_EQUAL:
            opcode = IR_EQ;
            type = IR_BOOL;
            break;

        case OP_NOT_EQUAL:
            opcode = IR_NE;
            type = IR_BOOL;
            break;
        
        case OP_AND:
            case OP_OR:
            return generate_logical(
                generator,
                node,
                result
            );

        default:
            return IR_INVALID;
    }

    IROperand left;
    IROperand right;

    IRStatus status = generate_expression(
        generator,
        node->data.binary.left,
        &left
    );

    if (status != IR_OK)
        return status;

    status = generate_expression(
        generator,
        node->data.binary.right,
        &right
    );

    if (status != IR_OK)
        return status;

    size_t id;

    status = ir_new_temporary(
        generator->program,
        type,
        &id
    );

    if (status != IR_OK)
        return status;

    IRInstruction instruction = {0};

    instruction.op = opcode;
    instruction.destination = ir_temporary(id);
    instruction.left = left;
    instruction.right = right;

    status = ir_emit(
        generator->program,
        instruction
    );

    if (status != IR_OK)
        return status;

    *result = ir_temporary(id);

    return IR_OK;
}

static IRStatus generate_unary(
    IRGenerator *generator,
    const ASTNode *node,
    IROperand *result
)
{
    if (node->data.unary.operator != OP_NEGATE)
        return IR_INVALID;

    IROperand operand;

    IRStatus status = generate_expression(
        generator,
        node->data.unary.operand,
        &operand
    );

    if (status != IR_OK)
        return status;

    size_t id;

    status = ir_new_temporary(
        generator->program,
        IR_INT,
        &id
    );

    if (status != IR_OK)
        return status;

    IRInstruction instruction = {0};

    instruction.op = IR_NEGATE;
    instruction.destination = ir_temporary(id);
    instruction.left = operand;

    status = ir_emit(
        generator->program,
        instruction
    );

    if (status != IR_OK)
        return status;

    *result = ir_temporary(id);

    return IR_OK;
}
static IRStatus generate_expression(
    IRGenerator *generator,
    const ASTNode *node,
    IROperand *result
)
{
    if (node == NULL || result == NULL)
        return IR_INVALID;

    switch (node->type) {
        case AST_INTEGER_LITERAL:
            *result = ir_integer(
                node->data.integer_literal.lexeme
            );
            return IR_OK;

        case AST_BOOLEAN_LITERAL:
            *result = ir_boolean(
                node->data.boolean_literal.value
            );
            return IR_OK;

        case AST_IDENTIFIER: {
            Symbol *symbol = symbol_table_lookup(
                &generator->symbols,
                node->data.identifier.name
            );

            if (symbol == NULL || symbol->ir_id == SIZE_MAX)
                return IR_INVALID;

            *result = ir_variable(symbol->ir_id);

            return IR_OK;
        }

        case AST_BINARY_EXPRESSION:
            return generate_binary(
                generator,
                node,
                result
            );

        case AST_UNARY_EXPRESSION:
            return generate_unary(
                generator,
                node,
                result
            );

        default:
            return IR_INVALID;
    }
}
static IRStatus emit_copy(
    IRGenerator *generator,
    size_t id,
    IROperand value
)
{
    IRInstruction instruction = {0};
    instruction.op = IR_COPY;
    instruction.destination = ir_variable(id);
    instruction.left = value;
    return ir_emit(generator->program, instruction);
}
static IRStatus generate_declaration(
    IRGenerator *generator,
    const ASTNode *node
)
{
    Type type;
    IRType ir_type;
    switch (node->data.variable_declaration.declared_type) {
        case AST_TYPE_INT:
            type = TYPE_INT;
            ir_type = IR_INT;
            break;
        case AST_TYPE_BOOL:
            type = TYPE_BOOL;
            ir_type = IR_BOOL;
            break;
        default:
            return IR_INVALID;
    }
    size_t id;
    IRStatus status = ir_add_variable(
        generator->program,
        ir_type,
        &id
    );
    if (status != IR_OK)
        return status;
    Symbol *symbol = symbol_create(
        node->data.variable_declaration.name,
        type,
        generator->symbols.current_scope->level,
        node->line,
        node->column,
        NULL
    );
    if (symbol == NULL)
        return IR_NO_MEMORY;
    symbol->ir_id = id;
    SymbolTableStatus inserted = symbol_table_insert(
        &generator->symbols,
        symbol
    );
    if (inserted != SYMBOL_TABLE_OK) {
        symbol_destroy(symbol);
        return inserted == SYMBOL_TABLE_DUPLICATE
            ? IR_INVALID
            : IR_NO_MEMORY;
    }
    const ASTNode *initializer =
        node->data.variable_declaration.initializer;
    if (initializer == NULL)
        return IR_OK;
    IROperand operand;
    status = generate_expression(
        generator,
        initializer,
        &operand
    );
    if (status != IR_OK)
        return status;
    return emit_copy(generator, id, operand);
}
static IRStatus generate_assignment(
    IRGenerator *generator,
    const ASTNode *node
)
{
    Symbol *symbol = symbol_table_lookup(
        &generator->symbols,
        node->data.assignment.name
    );
    if (symbol == NULL || symbol->ir_id == SIZE_MAX)
        return IR_INVALID;
    IROperand operand;
    IRStatus status = generate_expression(
        generator,
        node->data.assignment.value,
        &operand
    );
    if (status != IR_OK)
        return status;
    return emit_copy(
        generator,
        symbol->ir_id,
        operand
    );
}
static IRStatus generate_statements(
    IRGenerator *generator,
    const ASTNodeList *statements
)
{
    for (size_t i = 0; i < statements->count; i++) {
        IRStatus status = generate_statement(
            generator,
            statements->items[i]
        );
        if (status != IR_OK)
            return status;
    }
    return IR_OK;
}
static IRStatus emit_label(
    IRGenerator *generator,
    size_t label
)
{
    IRInstruction instruction = {0};

    instruction.op = IR_LABEL;
    instruction.label = label;

    return ir_emit(
        generator->program,
        instruction
    );
}
static IRStatus emit_goto(
    IRGenerator *generator,
    size_t label
)
{
    IRInstruction instruction = {0};

    instruction.op = IR_GOTO;
    instruction.label = label;

    return ir_emit(
        generator->program,
        instruction
    );
}
static IRStatus emit_if_false(
    IRGenerator *generator,
    IROperand condition,
    size_t label
)
{
    IRInstruction instruction = {0};

    instruction.op = IR_IF_FALSE;
    instruction.left = condition;
    instruction.label = label;

    return ir_emit(
        generator->program,
        instruction
    );
}
static IRStatus generate_if(
    IRGenerator *generator,
    const ASTNode *node
)
{
    IROperand condition;

    IRStatus status = generate_expression(
        generator,
        node->data.if_statement.condition,
        &condition
    );

    if (status != IR_OK)
        return status;

    size_t false_label;

    status = ir_new_label(
        generator->program,
        &false_label
    );

    if (status != IR_OK)
        return status;

    status = emit_if_false(
        generator,
        condition,
        false_label
    );

    if (status != IR_OK)
        return status;

    status = generate_statement(
        generator,
        node->data.if_statement.then_branch
    );

    if (status != IR_OK)
        return status;

    if (node->data.if_statement.else_branch == NULL)
        return emit_label(generator, false_label);

    size_t end_label;

    status = ir_new_label(
        generator->program,
        &end_label
    );

    if (status != IR_OK)
        return status;

    status = emit_goto(
        generator,
        end_label
    );

    if (status != IR_OK)
        return status;

    status = emit_label(
        generator,
        false_label
    );

    if (status != IR_OK)
        return status;

    status = generate_statement(
        generator,
        node->data.if_statement.else_branch
    );

    if (status != IR_OK)
        return status;

    return emit_label(generator, end_label);
}
static IRStatus generate_while(
    IRGenerator *generator,
    const ASTNode *node
)
{
    size_t start_label;
    size_t end_label;

    IRStatus status = ir_new_label(
        generator->program,
        &start_label
    );

    if (status != IR_OK)
        return status;

    status = ir_new_label(
        generator->program,
        &end_label
    );

    if (status != IR_OK)
        return status;

    status = emit_label(
        generator,
        start_label
    );

    if (status != IR_OK)
        return status;

    IROperand condition;

    status = generate_expression(
        generator,
        node->data.while_statement.condition,
        &condition
    );

    if (status != IR_OK)
        return status;

    status = emit_if_false(
        generator,
        condition,
        end_label
    );

    if (status != IR_OK)
        return status;

    status = generate_statement(
        generator,
        node->data.while_statement.body
    );

    if (status != IR_OK)
        return status;

    status = emit_goto(
        generator,
        start_label
    );

    if (status != IR_OK)
        return status;

    return emit_label(generator, end_label);
}

static IRStatus generate_statement(
    IRGenerator *generator,
    const ASTNode *node
)
{
    if (node == NULL)
        return IR_INVALID;
    switch (node->type) {
        case AST_PROGRAM:
            return generate_statements(
                generator,
                &node->data.program.statements
            );
        case AST_BLOCK: {
            if (symbol_table_enter_scope(
                    &generator->symbols
                ) != SYMBOL_TABLE_OK)
                return IR_NO_MEMORY;
            IRStatus status = generate_statements(
                generator,
                &node->data.block.statements
            );
            symbol_table_exit_scope(
                &generator->symbols
            );
            return status;
        }
        case AST_VARIABLE_DECLARATION:
            return generate_declaration(generator, node);
        case AST_ASSIGNMENT:
            return generate_assignment(generator, node);
        case AST_IF:
            return generate_if(generator, node);
        case AST_WHILE:
            return generate_while(generator, node);
        case AST_PRINT: {
            IROperand operand;
            IRStatus status = generate_expression(
                generator,
                node->data.print_statement.expression,
                &operand
            );
            if (status != IR_OK)
                return status;
            IRInstruction instruction = {0};
            instruction.op = IR_PRINT;
            instruction.left = operand;
            return ir_emit(
                generator->program,
                instruction
            );
        }
        default:
            return IR_INVALID;
    }
}
IRStatus ir_generate(
    const ASTNode *root,
    IRProgram **result
)
{
    if (result == NULL)
        return IR_INVALID;
    *result = NULL;
    if (root == NULL || root->type != AST_PROGRAM)
        return IR_INVALID;
    IRGenerator generator = {0};
    generator.program = ir_create();
    if (generator.program == NULL)
        return IR_NO_MEMORY;
    if (symbol_table_init(
            &generator.symbols
        ) != SYMBOL_TABLE_OK) {
        symbol_table_destroy(&generator.symbols);
        ir_destroy(generator.program);
        return IR_NO_MEMORY;
    }
    IRStatus status = generate_statement(
        &generator,
        root
    );
    symbol_table_destroy(&generator.symbols);
    if (status != IR_OK) {
        ir_destroy(generator.program);
        return status;
    }
    *result = generator.program;
    return IR_OK;
}