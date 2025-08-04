%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codegen.h"

void yyerror(const char *s);
int yylex(void);

extern int line_number;
%}

%union {
    double number;
    char* string;
    struct ast_node* node;
}

%token <string> ID STRING
%token <number> NUMBER
%token IF ELSE WHILE
%token PLUS MINUS MULTIPLY DIVIDE
%token LPAREN RPAREN LBRACE RBRACE LBRACKET RBRACKET
%token ASSIGN COMMA SEMICOLON DOLLAR
%token EQ NEQ LT LTE GT GTE AND OR NOT

%type <node> program statement statements expression
%type <node> assignment conditional loop function_call
%type <node> block opt_else arg_list
%type <node> array_literal array_elements array_access array_assignment

%left OR
%left AND
%left EQ NEQ
%left LT LTE GT GTE
%left PLUS MINUS
%left MULTIPLY DIVIDE
%right NOT
%left LBRACKET  /* For array access with higher precedence */

%%

program
    : statements
    {
        execute_program($1);
    }
    ;

statements
    : statement
    {
        $$ = $1;
    }
    | statements statement
    {
        $$ = create_sequence($1, $2);
    }
    ;

statement
    : assignment SEMICOLON
    {
        $$ = $1;
    }
    | array_assignment SEMICOLON
    {
        $$ = $1;
    }
    | conditional
    {
        $$ = $1;
    }
    | loop
    {
        $$ = $1;
    }
    | function_call SEMICOLON
    {
        $$ = $1;
    }
    | block
    {
        $$ = $1;
    }
    ;

assignment
    : ID ASSIGN expression
    {
        $$ = create_assignment($1, $3);
    }
    ;

array_assignment
    : ID LBRACKET expression RBRACKET ASSIGN expression
    {
        $$ = create_array_assignment($1, $3, $6);
    }
    ;

array_access
    : ID LBRACKET expression RBRACKET
    {
        $$ = create_array_access($1, $3);
    }
    ;

array_literal
    : LBRACKET array_elements RBRACKET
    {
        int is_nested = 0;
        AstNode* current = $2;
        while (current != NULL) {
            if (current->type == NODE_SEQUENCE) {
                if (current->data.sequence.first->type == NODE_ARRAY_LITERAL) {
                    is_nested = 1;
                    break;
                }
                current = current->data.sequence.second;
            } else if (current->type == NODE_ARRAY_LITERAL) {
                is_nested = 1;
                break;
            } else {
                break;
            }
        }
        $$ = create_nested_array_literal($2, is_nested);
    }
    | LBRACKET RBRACKET
    {
        $$ = create_array_literal(NULL);
    }
    ;

array_elements
    : expression
    {
        $$ = $1;
    }
    | array_elements COMMA expression
    {
        $$ = create_arg_list($1, $3);
    }
    ;

conditional
    : IF LPAREN expression RPAREN block opt_else
    {
        $$ = create_if($3, $5, $6);
    }
    ;

opt_else
    : ELSE block
    {
        $$ = $2;
    }
    | /* empty */
    {
        $$ = create_noop();
    }
    ;

loop
    : WHILE LPAREN expression RPAREN block
    {
        $$ = create_while($3, $5);
    }
    ;

block
    : LBRACE statements RBRACE
    {
        $$ = $2;
    }
    | LBRACE DOLLAR RBRACE
    {
        $$ = create_noop();
    }
    ;

function_call
    : ID LPAREN arg_list RPAREN
    {
        $$ = create_function_call($1, $3);
    }
    ;

arg_list
    : expression
    {
        $$ = create_arg_list($1, NULL);
    }
    | arg_list COMMA expression
    {
        $$ = create_arg_list($3, $1);
    }
    | /* empty */
    {
        $$ = NULL;
    }
    ;

expression
    : NUMBER
    {
        $$ = create_number($1);
    }
    | ID
    {
        $$ = create_identifier($1);
    }
    | STRING
    {
        $$ = create_string($1);
    }
    | expression PLUS expression
    {
        $$ = create_binary_op(OP_ADD, $1, $3);
    }
    | expression MINUS expression
    {
        $$ = create_binary_op(OP_SUB, $1, $3);
    }
    | expression MULTIPLY expression
    {
        $$ = create_binary_op(OP_MUL, $1, $3);
    }
    | expression DIVIDE expression
    {
        $$ = create_binary_op(OP_DIV, $1, $3);
    }
    | expression EQ expression
    {
        $$ = create_binary_op(OP_EQ, $1, $3);
    }
    | expression NEQ expression
    {
        $$ = create_binary_op(OP_NEQ, $1, $3);
    }
    | expression LT expression
    {
        $$ = create_binary_op(OP_LT, $1, $3);
    }
    | expression LTE expression
    {
        $$ = create_binary_op(OP_LTE, $1, $3);
    }
    | expression GT expression
    {
        $$ = create_binary_op(OP_GT, $1, $3);
    }
    | expression GTE expression
    {
        $$ = create_binary_op(OP_GTE, $1, $3);
    }
    | expression AND expression
    {
        $$ = create_binary_op(OP_AND, $1, $3);
    }
    | expression OR expression
    {
        $$ = create_binary_op(OP_OR, $1, $3);
    }
    | NOT expression
    {
        $$ = create_unary_op(OP_NOT, $2);
    }
    | LPAREN expression RPAREN
    {
        $$ = $2;
    }
    | MINUS expression
    {
        $$ = create_binary_op(OP_SUB, create_number(0), $2);
    }
    | function_call
    {
        $$ = $1;
    }
    | array_access
    {
        $$ = $1;
    }
    | array_access LBRACKET expression RBRACKET
    {
        $$ = create_nested_array_access($1, $3);
    }
    | array_literal
    {
        $$ = $1;
    }
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Error at line %d: %s\n", line_number, s);
}

int main(int argc, char *argv[]) {
    // Process command line arguments
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--debug") == 0) {
            debug_mode = 1;
        }
    }
    
    init_symbol_table();
    yyparse();
    free_symbol_table();
    return 0;
} 