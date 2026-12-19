cmake_minimum_required(VERSION 4.3)
project(Meow C)

set(CMAKE_C_STANDARD 11)

add_executable(Meow
        main.c main.h
        translator.c translator.h
        error.c error.h
)
