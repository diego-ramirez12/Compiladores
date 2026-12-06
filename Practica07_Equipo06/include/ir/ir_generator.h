#ifndef MINIC_IR_GENERATOR_H
#define MINIC_IR_GENERATOR_H

#include "ast/ast.h"
#include "ir/ir.h"

IRStatus ir_generate(const ASTNode *root, IRProgram **result);

#endif