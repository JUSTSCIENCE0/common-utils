# Copyright (c) 2026, Yakov Usoltsev
# Email: yakovmen62@gmail.com
#
# License: MIT

cmake_minimum_required(VERSION 3.22)

project(log-demo)

add_executable(log-demo
    main.cpp
)

target_link_libraries(log-demo
    PRIVATE
        common-utils
)

set_property(TARGET log-demo PROPERTY FOLDER "apps")
target_interface_group(common-utils)
