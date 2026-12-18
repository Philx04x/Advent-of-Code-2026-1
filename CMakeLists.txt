cmake_minimum_required(VERSION 4.4)
project(AoC_1 C)

set(CMAKE_C_STANDARD 23)

add_executable(AoC_1 main.c
        src/file_parser.c
        include/file_parser.h
        src/digit_parser.c
        include/digit_parser.h
        include/digit_counter.h
        include/utils.h
        src/utils.c)
