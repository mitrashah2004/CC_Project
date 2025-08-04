#ifndef AST_NODES_H
#define AST_NODES_H

#include "../../ast_types.h"

// AST node creation functions
AstNode* create_number(double value);
AstNode* create_identifier(char* name);
AstNode* create_string(char* value);
AstNode* create_binary_op(OpType op, AstNode* left, AstNode* right);
AstNode* create_unary_op(OpType op, AstNode* operand);
AstNode* create_assignment(char* name, AstNode* value);
AstNode* create_sequence(AstNode* first, AstNode* second);
AstNode* create_function_call(char* name, AstNode* args);
AstNode* create_noop(void);
AstNode* create_arg_list(AstNode* arg, AstNode* rest);

// Array functions
AstNode* create_array_literal(AstNode* elements);
AstNode* create_array_access(char* name, AstNode* index);
AstNode* create_array_assignment(char* name, AstNode* index, AstNode* value);
AstNode* create_nested_array_literal(AstNode* elements, int is_nested);
AstNode* create_nested_array_access(AstNode* array, AstNode* index);

// Function to free the AST
void free_ast(AstNode* node);

#endif // AST_NODES_H 