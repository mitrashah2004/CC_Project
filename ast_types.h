#ifndef AST_TYPES_H
#define AST_TYPES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node types
typedef enum {
    NODE_NUMBER,
    NODE_IDENTIFIER,
    NODE_STRING,        // String literal type
    NODE_BINARY_OP,
    NODE_UNARY_OP,
    NODE_ASSIGNMENT,
    NODE_IF,
    NODE_WHILE,
    NODE_SEQUENCE,
    NODE_FUNCTION_CALL,
    NODE_NOOP,
    NODE_ARRAY_LITERAL,    // New: Array literal [1, 2, 3]
    NODE_ARRAY_ACCESS,     // New: Array access arr[index]
    NODE_ARRAY_ASSIGNMENT, // New: Array assignment arr[index] = value
    NODE_NESTED_ARRAY_ACCESS // New: Nested array access arr[i][j]
} NodeType;

// Operation types
typedef enum {
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_DIV,
    OP_EQ,
    OP_NEQ,
    OP_LT,
    OP_LTE,
    OP_GT,
    OP_GTE,
    OP_AND,
    OP_OR,
    OP_NOT
} OpType;

// Forward declaration to resolve circular dependency
struct ast_node;

// Maximum array size and dimensions
#define MAX_ARRAY_SIZE 100
#define MAX_ARRAY_DIMENSIONS 10
#define MAX_NESTED_DEPTH 5  // Maximum depth for nested arrays

// Array type to store arrays
typedef struct {
    double values[MAX_ARRAY_SIZE];  // Values in the array
    int size;                       // Current size of the array
    int dimensions[MAX_ARRAY_DIMENSIONS]; // Size of each dimension for multi-dimensional arrays
    int num_dimensions;             // Number of dimensions
    int is_nested;                  // Flag to indicate if this is a nested array
} ArrayValue;

// AST node structure
typedef struct ast_node {
    NodeType type;
    struct ast_node* parent;  // Parent node pointer (for easier traversal)
    union {
        double number;
        char* identifier;
        char* string;         // String literal value
        struct {
            OpType op;
            struct ast_node* left;
            struct ast_node* right;
        } binary;
        struct {
            OpType op;
            struct ast_node* operand;
        } unary;
        struct {
            char* name;
            struct ast_node* value;
        } assignment;
        struct {
            struct ast_node* condition;
            struct ast_node* if_branch;
            struct ast_node* else_branch;
        } if_stmt;
        struct {
            struct ast_node* condition;
            struct ast_node* body;
        } while_loop;
        struct {
            struct ast_node* first;
            struct ast_node* second;
        } sequence;
        struct {
            char* name;
            struct ast_node* args;
        } function_call;
        struct {
            struct ast_node* elements;   // Elements in the array literal (as a sequence)
            int count;                  // Number of elements
            int is_nested;              // Flag to indicate if this is a nested array
        } array_literal;
        struct {
            char* name;                // Array name
            struct ast_node* index;    // Index expression
        } array_access;
        struct {
            char* name;                // Array name
            struct ast_node* index;    // Index expression
            struct ast_node* value;    // Value to assign
        } array_assignment;
        struct {
            struct ast_node* array;    // Array expression (can be identifier or another array access)
            struct ast_node* index;    // Index expression
        } nested_array_access;
    } data;
} AstNode;

// Symbol types
typedef enum {
    SYMBOL_SCALAR,
    SYMBOL_ARRAY
} SymbolType;

// Symbol table entry
typedef struct symbol_entry {
    char* name;
    SymbolType type;
    union {
        double scalar_value;
        ArrayValue array_value;
    } value;
    struct symbol_entry* next;
} SymbolEntry;

#endif // AST_TYPES_H 