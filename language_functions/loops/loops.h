#ifndef LOOPS_H
#define LOOPS_H

#include "../../ast_types.h"

// Function declarations for loops
AstNode* create_while(AstNode* condition, AstNode* body);
void execute_while_loop(AstNode* node);

#endif // LOOPS_H 