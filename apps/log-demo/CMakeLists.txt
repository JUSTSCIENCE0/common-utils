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

add_custom_target(log-demo-config
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:log-demo>"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/log-demo.log.json"
            "$<TARGET_FILE_DIR:log-demo>/log-demo.log.json"
    COMMENT "Copying log-demo.log.json to the executable directory"
    VERBATIM
)
add_dependencies(log-demo log-demo-config)
