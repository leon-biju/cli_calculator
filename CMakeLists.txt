cmake_minimum_required(VERSION 4.1)
project(cli_calculator)

set(CMAKE_CXX_STANDARD 23)

add_executable(cli_calculator main.cpp
        lexer.cpp
        lexer.h
        parser.h
        parser.cpp
        interpret.h)
