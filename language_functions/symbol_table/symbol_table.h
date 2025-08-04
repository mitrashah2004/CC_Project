#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include "../../ast_types.h"

// External symbol table
extern SymbolEntry* symbol_table;

// Symbol table functions
void init_symbol_table(void);
void free_symbol_table(void);

// Scalar value functions
double get_symbol_value(const char* name);
void set_symbol_value(const char* name, double value);

// Array value functions
double get_array_element(const char* name, int index);
void set_array_element(const char* name, int index, double value);
void set_array_values(const char* name, double* values, int size);
int get_array_size(const char* name);
ArrayValue* get_array(const char* name);

// Nested array functions
double get_nested_array_element(ArrayValue* array, int index);
void set_nested_array_element(ArrayValue* array, int index, double value);
void create_nested_array(const char* name, int rows, int cols);
void set_nested_array_values(const char* name, double** values, int rows, int cols);
ArrayValue* get_nested_array_row(const char* name, int row);

#endif // SYMBOL_TABLE_H 