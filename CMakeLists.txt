cmake_minimum_required(VERSION 3.30)
project(Xsv
    VERSION 0.0.1
    DESCRIPTION "A project to read *-separated values-files"
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_library(Xsv
  src/trim.cpp
  src/xsv_field.cpp
  src/xsv_field_validator.cpp
  src/xsv_file.cpp
  src/xsv_parser.cpp
)

target_compile_options(Xsv PRIVATE -Wall -Wextra -Werror -Wpedantic)

target_include_directories(Xsv PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_subdirectory(test)
enable_testing()
