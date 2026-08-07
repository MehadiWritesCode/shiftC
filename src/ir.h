#ifndef IR_H
#define IR_H
#include "ast.h"

void init_symbol_table();
void semantic_check(ASTNode *node);
void cleanup_symbol_table();

#endif