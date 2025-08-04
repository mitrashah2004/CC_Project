#include "ast_nodes.h"

// AST node creation functions
AstNode* create_number(double value) {
    AstNode* node = malloc(sizeof(AstNode));
    node->type = NODE_NUMBER;
    node->parent = NULL;  // Initialize parent to NULL
    node->data.number = value;
    return node;
}

AstNode* create_identifier(char* name) {
    AstNode* node = malloc(sizeof(AstNode));
    node->type = NODE_IDENTIFIER;
    node->parent = NULL;  // Initialize parent to NULL
    node->data.identifier = strdup(name);
    return node;
}

AstNode* create_string(char* value) {
    AstNode* node = malloc(sizeof(AstNode));
    node->type = NODE_STRING;
    node->parent = NULL;  // Initialize parent to NULL
    node->data.string = strdup(value);
    return node;
}

AstNode* create_binary_op(OpType op, AstNode* left, AstNode* right) {
    AstNode* node = malloc(sizeof(AstNode));
    node->type = NODE_BINARY_OP;
    node->parent = NULL;  // Initialize parent to NULL
    node->data.binary.op = op;
    node->data.binary.left = left;
    node->data.binary.right = right;
    
    // Set the parent pointers for children
    if (left) left->parent = node;
    if (right) right->parent = node;
    
    return node;
}

AstNode* create_unary_op(OpType op, AstNode* operand) {
    AstNode* node = malloc(sizeof(AstNode));
    node->type = NODE_UNARY_OP;
    node->parent = NULL;  // Initialize parent to NULL
    node->data.unary.op = op;
    node->data.unary.operand = operand;
    
    // Set the parent pointer for child
    if (operand) operand->parent = node;
    
    return node;
}

AstNode* create_assignment(char* name, AstNode* value) {
    AstNode* node = malloc(sizeof(AstNode));
    node->type = NODE_ASSIGNMENT;
    node->parent = NULL;  // Initialize parent to NULL
    node->data.assignment.name = strdup(name);
    node->data.assignment.value = value;
    
    // Set the parent pointer for child
    if (value) value->parent = node;
    
    return node;
}

AstNode* create_sequence(AstNode* first, AstNode* second) {
    AstNode* node = malloc(sizeof(AstNode));
    node->type = NODE_SEQUENCE;
    node->parent = NULL;  // Initialize parent to NULL
    node->data.sequence.first = first;
    node->data.sequence.second = second;
    
    // Set the parent pointers for children
    if (first) first->parent = node;
    if (second) second->parent = node;
    
    return node;
}

AstNode* create_function_call(char* name, AstNode* args) {
    AstNode* node = malloc(sizeof(AstNode));
    node->type = NODE_FUNCTION_CALL;
    node->parent = NULL;  // Initialize parent to NULL
    node->data.function_call.name = strdup(name);
    node->data.function_call.args = args;
    
    // Set the parent pointer for child
    if (args) args->parent = node;
    
    return node;
}

AstNode* create_noop(void) {
    AstNode* node = malloc(sizeof(AstNode));
    node->type = NODE_NOOP;
    node->parent = NULL;  // Initialize parent to NULL
    return node;
}

AstNode* create_arg_list(AstNode* arg, AstNode* rest) {
    if (arg == NULL) return rest;
    
    // For array elements, we want to preserve the correct order
    // In the parser, elements come in left-to-right but our sequence
    // structure would reverse them. We need to append the new arg to the end.
    if (rest == NULL) {
        return arg;
    } else {
        // Find the last node in the sequence
        AstNode* last = rest;
        while (last->type == NODE_SEQUENCE && last->data.sequence.second != NULL) {
            last = last->data.sequence.second;
        }
        
        // If the last node is a sequence with NULL second, set its second to the new arg
        if (last->type == NODE_SEQUENCE && last->data.sequence.second == NULL) {
            last->data.sequence.second = arg;
            if (arg) arg->parent = last;  // Set parent pointer
            return rest;
        } else {
            // Otherwise create a new sequence with last as first and arg as second
            AstNode* node = create_sequence(last, arg);
            return node;
        }
    }
}

// New array functions
AstNode* create_array_literal(AstNode* elements) {
    AstNode* node = malloc(sizeof(AstNode));
    node->type = NODE_ARRAY_LITERAL;
    node->parent = NULL;  // Initialize parent to NULL
    node->data.array_literal.elements = elements;
    node->data.array_literal.is_nested = 0;  // Default to non-nested
    
    // Set parent pointer
    if (elements) elements->parent = node;
    
    // Count the number of elements
    int count = 0;
    AstNode* current = elements;
    while (current != NULL) {
        count++;
        if (current->type != NODE_SEQUENCE) break;
        current = current->data.sequence.second;
    }
    
    node->data.array_literal.count = count;
    return node;
}

AstNode* create_nested_array_literal(AstNode* elements, int is_nested) {
    AstNode* node = create_array_literal(elements);
    node->data.array_literal.is_nested = is_nested;
    return node;
}

AstNode* create_array_access(char* name, AstNode* index) {
    AstNode* node = malloc(sizeof(AstNode));
    node->type = NODE_ARRAY_ACCESS;
    node->parent = NULL;  // Initialize parent to NULL
    node->data.array_access.name = strdup(name);
    node->data.array_access.index = index;
    
    // Set parent pointer
    if (index) index->parent = node;
    
    return node;
}

AstNode* create_nested_array_access(AstNode* array, AstNode* index) {
    AstNode* node = malloc(sizeof(AstNode));
    node->type = NODE_NESTED_ARRAY_ACCESS;
    node->parent = NULL;  // Initialize parent to NULL
    node->data.nested_array_access.array = array;
    node->data.nested_array_access.index = index;
    
    // Set parent pointers
    if (array) array->parent = node;
    if (index) index->parent = node;
    
    return node;
}

AstNode* create_array_assignment(char* name, AstNode* index, AstNode* value) {
    AstNode* node = malloc(sizeof(AstNode));
    node->type = NODE_ARRAY_ASSIGNMENT;
    node->parent = NULL;  // Initialize parent to NULL
    node->data.array_assignment.name = strdup(name);
    node->data.array_assignment.index = index;
    node->data.array_assignment.value = value;
    
    // Set parent pointers
    if (index) index->parent = node;
    if (value) value->parent = node;
    
    return node;
}

void free_ast(AstNode* node) {
    if (node == NULL) return;

    switch (node->type) {
        case NODE_IDENTIFIER:
            free(node->data.identifier);
            break;
        
        case NODE_STRING:
            free(node->data.string);
            break;
        
        case NODE_BINARY_OP:
            free_ast(node->data.binary.left);
            free_ast(node->data.binary.right);
            break;
        
        case NODE_UNARY_OP:
            free_ast(node->data.unary.operand);
            break;
        
        case NODE_ASSIGNMENT:
            free(node->data.assignment.name);
            free_ast(node->data.assignment.value);
            break;
        
        case NODE_IF:
            free_ast(node->data.if_stmt.condition);
            free_ast(node->data.if_stmt.if_branch);
            free_ast(node->data.if_stmt.else_branch);
            break;
        
        case NODE_WHILE:
            free_ast(node->data.while_loop.condition);
            free_ast(node->data.while_loop.body);
            break;
        
        case NODE_SEQUENCE:
            free_ast(node->data.sequence.first);
            free_ast(node->data.sequence.second);
            break;
        
        case NODE_FUNCTION_CALL:
            free(node->data.function_call.name);
            free_ast(node->data.function_call.args);
            break;
            
        case NODE_ARRAY_LITERAL:
            free_ast(node->data.array_literal.elements);
            break;
            
        case NODE_ARRAY_ACCESS:
            free(node->data.array_access.name);
            free_ast(node->data.array_access.index);
            break;
            
        case NODE_ARRAY_ASSIGNMENT:
            free(node->data.array_assignment.name);
            free_ast(node->data.array_assignment.index);
            free_ast(node->data.array_assignment.value);
            break;
            
        case NODE_NESTED_ARRAY_ACCESS:
            free_ast(node->data.nested_array_access.array);
            free_ast(node->data.nested_array_access.index);
            break;
        
        case NODE_NUMBER:
        case NODE_NOOP:
            break;
    }
    
    free(node);
} 