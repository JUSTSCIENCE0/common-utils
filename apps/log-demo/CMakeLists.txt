# Copyright (c) 2026, Yakov Usoltsev
# Email: yakovmen62@gmail.com
#
# License: MIT

cmake_minimum_required(VERSION 3.22)

project(log-demo)

add_executable(log-demo
    main.cpp
)

function(copy_log_config target)
    add_custom_target(${target}-config
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:${target}>"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${CMAKE_CURRENT_SOURCE_DIR}/${target}.log.json"
                "$<TARGET_FILE_DIR:${target}>/${target}.log.json"
        COMMENT "Copying ${target}.log.json"
        VERBATIM
    )
    add_dependencies(${target} ${target}-config)
endfunction()

copy_log_config(log-demo)

add_library(log-plugin-a MODULE plugin.cpp)
target_compile_definitions(log-plugin-a
    PRIVATE
        LOG_DEMO_DYNAMIC_PLUGIN
)

add_library(log-plugin-b SHARED plugin.cpp)

foreach(plugin IN ITEMS log-plugin-a log-plugin-b)
    target_link_libraries(${plugin}
        PRIVATE
            common-utils
    )
    target_compile_definitions(${plugin}
        PRIVATE
            PLUGIN_NAME="${plugin}"
    )
    set_target_properties(${plugin} PROPERTIES FOLDER "apps")
    copy_log_config(${plugin})
endforeach()

target_compile_definitions(log-demo
    PRIVATE
        PLUGIN_A="$<TARGET_FILE_NAME:log-plugin-a>"
)
add_dependencies(log-demo log-plugin-a)

target_link_libraries(log-demo
    PRIVATE
        common-utils
        log-plugin-b
        ${CMAKE_DL_LIBS}
)

set_property(TARGET log-demo PROPERTY FOLDER "apps")
target_interface_group(common-utils)
