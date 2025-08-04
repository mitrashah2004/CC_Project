cmake_minimum_required(VERSION 3.10)
project(wizuall)

# Find required packages
find_package(FLEX REQUIRED)
find_package(BISON REQUIRED)

# Flex and Bison setup
BISON_TARGET(Parser parser.y ${CMAKE_CURRENT_BINARY_DIR}/parser.tab.c
             DEFINES_FILE ${CMAKE_CURRENT_BINARY_DIR}/parser.tab.h)
FLEX_TARGET(Scanner lexer.l ${CMAKE_CURRENT_BINARY_DIR}/lexer.c)
ADD_FLEX_BISON_DEPENDENCY(Scanner Parser)

# Include directories
include_directories(
    ${CMAKE_CURRENT_BINARY_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/language_functions
)

# Find all source files
file(GLOB_RECURSE LANGUAGE_FUNCTIONS 
    "language_functions/*.c"
    "language_functions/*/*.c"
)

# Add executable
add_executable(wizuall
    ${BISON_Parser_OUTPUTS}
    ${FLEX_Scanner_OUTPUTS}
    codegen.c
    ${LANGUAGE_FUNCTIONS}
)

# Set C standard
set_property(TARGET wizuall PROPERTY C_STANDARD 11) 