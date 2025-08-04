# Wizuall Programming Language

A simple programming language implementation with a modular architecture.

## Project Structure

- `ast_types.h`: Core types and structures
- `language_functions/`: Modular implementation of language features
  - `symbol_table/`: Variable handling
  - `conditionals/`: If/else statements
  - `loops/`: Loop constructs
  - `ast_nodes/`: AST node creation and management
  - `execution.c`: Core execution logic

## Language Features

### Basic Operations

- Variables and assignments
- Arithmetic operations (+, -, \*, /)
- Comparison operators (==, !=, <, <=, >, >=)
- Logical operators (&&, ||, !)
- Function calls (built-in functions like print)

### Control Flow

- If/else statements
- While loops
- Code blocks

### Arrays

- Array literals: `arr = [1, 2, 3, 4, 5];`
- Array access: `value = arr[2];`
- Array assignment: `arr[0] = 10;`
- Nested arrays (simulated using 1D arrays with indexing)
- Dynamic array creation and manipulation

## Building the Project

### Prerequisites

- CMake (3.10 or higher)
- GCC or Clang compiler
- Flex (for lexer generation)
- Bison (for parser generation)

### Build Instructions

The project uses CMake as its build system. You can build it using the provided script:

```bash
./build.sh
```

This will:

1. Create a `build` directory
2. Generate the build files with CMake
3. Build the project
4. Copy the executable to the project root

### Cleaning the Project

To clean all generated files:

```bash
./clean.sh
```

### Manual Build

You can also build manually with CMake:

```bash
mkdir -p build
cd build
cmake ..
cmake --build .
```

The executable will be in the `build` directory.

## Examples

Check the `examples/` directory for sample code demonstrating language features:

- `examples/array_example.txt`: Demonstrates array operations, including initialization, access, and simulated multi-dimensional arrays
