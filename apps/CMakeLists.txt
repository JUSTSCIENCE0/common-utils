# Copyright (c) 2024, Yakov Usoltsev
# Email: yakovmen62@gmail.com
#
# License: MIT

cmake_minimum_required(VERSION 3.22)

add_subdirectory(cpu-descriptor)
add_subdirectory(cli-demo)
add_subdirectory(benchmark-demo)
add_subdirectory(ini-demo)
add_subdirectory(enum-demo)
add_subdirectory(json-demo)
if (ENABLE_CU_LOG_UTILS)
    add_subdirectory(log-demo)
endif()
