#include "conditionals.h"
#include "../symbol_table/symbol_table.h"
#include "../execution.h"

// Create an if statement node
AstNode* create_if(AstNode* condition, AstNode* if_branch, AstNode* else_branch) {
    AstNode* node = malloc(sizeof(AstNode));
    node->type = NODE_IF;
    node->data.if_stmt.condition = condition;
    node->data.if_stmt.if_branch = if_branch;
    node->data.if_stmt.else_branch = else_branch;
    return node;
}

// Execute an if statement
void execute_if_statement(AstNode* node) {
    if (node == NULL || node->type != NODE_IF) return;
    
    double condition = eval_expression(node->data.if_stmt.condition);
    if (condition)
        execute_node(node->data.if_stmt.if_branch);
    else
        execute_node(node->data.if_stmt.else_branch);
} 