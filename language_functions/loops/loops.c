#include "loops.h"
#include "../symbol_table/symbol_table.h"
#include "../execution.h"

// Create a while loop node
AstNode* create_while(AstNode* condition, AstNode* body) {
    AstNode* node = malloc(sizeof(AstNode));
    node->type = NODE_WHILE;
    node->data.while_loop.condition = condition;
    node->data.while_loop.body = body;
    return node;
}

// Execute a while loop
void execute_while_loop(AstNode* node) {
    if (node == NULL || node->type != NODE_WHILE) return;
    
    while (eval_expression(node->data.while_loop.condition))
        execute_node(node->data.while_loop.body);
} 