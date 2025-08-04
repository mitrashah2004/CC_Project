#ifndef CONDITIONALS_H
#define CONDITIONALS_H

#include "../../ast_types.h"

// Function declarations for conditionals
AstNode* create_if(AstNode* condition, AstNode* if_branch, AstNode* else_branch);
void execute_if_statement(AstNode* node);

#endif // CONDITIONALS_H 