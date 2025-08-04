#include "symbol_table.h"

// Global symbol table
SymbolEntry* symbol_table = NULL;

void init_symbol_table(void) {
    symbol_table = NULL;
}

void free_symbol_table(void) {
    SymbolEntry* current = symbol_table;
    while (current != NULL) {
        SymbolEntry* next = current->next;
        free(current->name);
        free(current);
        current = next;
    }
    symbol_table = NULL;
}

// Find or create a symbol table entry
static SymbolEntry* find_or_create_symbol(const char* name) {
    SymbolEntry* entry = symbol_table;
    while (entry != NULL) {
        if (strcmp(entry->name, name) == 0) {
            return entry;
        }
        entry = entry->next;
    }
    
    // If not found, create new entry
    SymbolEntry* new_entry = malloc(sizeof(SymbolEntry));
    new_entry->name = strdup(name);
    new_entry->type = SYMBOL_SCALAR;  // Default to scalar
    new_entry->value.scalar_value = 0.0;  // Default value
    new_entry->next = symbol_table;
    symbol_table = new_entry;
    
    return new_entry;
}

// Scalar value functions
double get_symbol_value(const char* name) {
    SymbolEntry* entry = find_or_create_symbol(name);
    
    if (entry->type == SYMBOL_SCALAR) {
        return entry->value.scalar_value;
    } else {
        // If trying to get a scalar value from an array, return first element or 0
        return (entry->value.array_value.size > 0) ? 
            entry->value.array_value.values[0] : 0.0;
    }
}

void set_symbol_value(const char* name, double value) {
    SymbolEntry* entry = find_or_create_symbol(name);
    
    // Convert to scalar if it was an array
    entry->type = SYMBOL_SCALAR;
    entry->value.scalar_value = value;
}

// Array functions
ArrayValue* get_array(const char* name) {
    SymbolEntry* entry = find_or_create_symbol(name);
    
    // Convert to array if it was a scalar
    if (entry->type == SYMBOL_SCALAR) {
        entry->type = SYMBOL_ARRAY;
        entry->value.array_value.size = 1;
        entry->value.array_value.values[0] = entry->value.scalar_value;
        entry->value.array_value.num_dimensions = 1;
        entry->value.array_value.dimensions[0] = 1;
        entry->value.array_value.is_nested = 0;
    }
    
    return &entry->value.array_value;
}

// Get element from array, supporting multi-dimensional access
double get_array_element(const char* name, int index) {
    ArrayValue* array = get_array(name);
    
    // Check if this is a multi-dimensional array access using row and column
    if (array->num_dimensions > 1 && index < 0) {
        // For special indexes, we handle them as 2D array access
        int row = -index / 1000;
        int col = -index % 1000;
        
        // Calculate the actual index based on dimensions
        index = row * array->dimensions[1] + col;
    }
    
    // Bounds checking
    if (index < 0 || index >= array->size) {
        // For negative indices, we return 0 but don't show error (used for array references)
        if (index < 0) return 0.0;
        
        printf("Array index out of bounds: %s[%d]\n", name, index);
        return 0.0;
    }
    
    return array->values[index];
}

void set_array_element(const char* name, int index, double value) {
    ArrayValue* array = get_array(name);
    
    // Convert multi-dimensional access if needed
    if (array->num_dimensions > 1 && index < 0) {
        // For special indexes, we handle them as 2D array access
        int row = -index / 1000;
        int col = -index % 1000;
        
        // Calculate the actual index based on dimensions
        index = row * array->dimensions[1] + col;
    }
    
    // Resize array if needed
    if (index >= array->size) {
        if (index >= MAX_ARRAY_SIZE) {
            printf("Array index exceeds maximum size: %s[%d]\n", name, index);
            return;
        }
        
        // Fill any gaps with zeros
        for (int i = array->size; i <= index; i++) {
            array->values[i] = 0.0;
        }
        
        array->size = index + 1;
        
        // Update dimensions if needed
        if (array->num_dimensions == 1) {
            array->dimensions[0] = array->size;
        }
    }
    
    array->values[index] = value;
}

void set_array_values(const char* name, double* values, int size) {
    if (size > MAX_ARRAY_SIZE) {
        size = MAX_ARRAY_SIZE;
        printf("Array truncated to maximum size: %d\n", MAX_ARRAY_SIZE);
    }
    
    SymbolEntry* entry = find_or_create_symbol(name);
    entry->type = SYMBOL_ARRAY;
    
    ArrayValue* array = &entry->value.array_value;
    array->size = size;
    
    for (int i = 0; i < size; i++) {
        array->values[i] = values[i];
    }
    
    // Set as 1D array
    array->num_dimensions = 1;
    array->dimensions[0] = size;
    array->is_nested = 0;
}

int get_array_size(const char* name) {
    ArrayValue* array = get_array(name);
    return array->size;
}

// Nested array functions
double get_nested_array_element(ArrayValue* array, int index) {
    // Bounds checking
    if (index < 0 || index >= array->size) {
        printf("Array index out of bounds in nested array: [%d]\n", index);
        return 0.0;
    }
    
    return array->values[index];
}

void set_nested_array_element(ArrayValue* array, int index, double value) {
    // Resize array if needed
    if (index >= array->size) {
        if (index >= MAX_ARRAY_SIZE) {
            printf("Array index exceeds maximum size in nested array: [%d]\n", index);
            return;
        }
        
        // Fill any gaps with zeros
        for (int i = array->size; i <= index; i++) {
            array->values[i] = 0.0;
        }
        
        array->size = index + 1;
        
        // Update dimensions
        if (array->num_dimensions == 1) {
            array->dimensions[0] = array->size;
        }
    }
    
    array->values[index] = value;
}

// Create a nested array with specified dimensions
void create_nested_array(const char* name, int rows, int cols) {
    if (rows * cols > MAX_ARRAY_SIZE) {
        printf("Nested array size exceeds maximum: %d x %d\n", rows, cols);
        rows = MAX_ARRAY_SIZE / cols;
    }
    
    SymbolEntry* entry = find_or_create_symbol(name);
    entry->type = SYMBOL_ARRAY;
    
    ArrayValue* array = &entry->value.array_value;
    array->size = rows * cols;
    array->num_dimensions = 2;
    array->dimensions[0] = rows;
    array->dimensions[1] = cols;
    array->is_nested = 1;
    
    // Initialize with zeros
    for (int i = 0; i < array->size; i++) {
        array->values[i] = 0.0;
    }
}

// Set all values in a nested array
void set_nested_array_values(const char* name, double** values, int rows, int cols) {
    create_nested_array(name, rows, cols);
    ArrayValue* array = get_array(name);
    
    // Fill with values
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int index = i * cols + j;
            if (index < MAX_ARRAY_SIZE) {
                array->values[index] = values[i][j];
            }
        }
    }
}

// Get a row from a nested array as its own array
ArrayValue* get_nested_array_row(const char* name, int row) {
    ArrayValue* array = get_array(name);
    
    if (!array->is_nested || array->num_dimensions < 2) {
        printf("Not a nested array: %s\n", name);
        return array;
    }
    
    if (row < 0 || row >= array->dimensions[0]) {
        printf("Row index out of bounds: %s[%d]\n", name, row);
        return array;
    }
    
    // Create a temporary array with the row data
    static ArrayValue row_array;
    int cols = array->dimensions[1];
    
    row_array.size = cols;
    row_array.num_dimensions = 1;
    row_array.dimensions[0] = cols;
    row_array.is_nested = 0;
    
    // Copy the values
    for (int j = 0; j < cols; j++) {
        int index = row * cols + j;
        row_array.values[j] = array->values[index];
    }
    
    return &row_array;
} 