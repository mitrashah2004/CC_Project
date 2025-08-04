#ifndef EXECUTION_H
#define EXECUTION_H

#include "../ast_types.h"

// Global debug flag
extern int debug_mode;

// Function declarations
double eval_expression(AstNode* node);
void execute_node(AstNode* node);
void execute_program(AstNode* node);
double handle_builtin_function(const char* name, AstNode* args);

#endif // EXECUTION_H 