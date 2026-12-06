#include "semantic/symbol.h"
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

Symbol *symbol_create(const char *name, Type type, int scope_level,
                      int line, int column, ASTNode *declaration)
{
    if (name == NULL) {
        return NULL;
    }

    Symbol *symbol = malloc(sizeof(*symbol));
    if (symbol == NULL) {
        return NULL;
    }

    size_t length = strlen(name) + 1;
    symbol->name = malloc(length);
    if (symbol->name == NULL) {
        free(symbol);
        return NULL;
    }

    memcpy(symbol->name, name, length);

    symbol->type = type;
    symbol->ir_id = SIZE_MAX;
    symbol->scope_level = scope_level;
    symbol->line = line;
    symbol->column = column;
    symbol->declaration = declaration;
    return symbol;
}

void symbol_destroy(Symbol *symbol)
{
    if (symbol == NULL) {
        return;
    }
    free(symbol->name);
    free(symbol);
}
