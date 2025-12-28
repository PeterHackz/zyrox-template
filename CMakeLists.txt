cmake_minimum_required(VERSION 3.16)
project(template LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_subdirectory(deps/zyrox)

add_executable(template
    src/main.c
    src/ivec2.c
)

target_include_directories(template PRIVATE include)

set(ZYROX_CONFIG_SRC
    ${CMAKE_SOURCE_DIR}/ZyroxConfig.js
)

set(ZYROX_CONFIG_DST
    ${CMAKE_BINARY_DIR}/ZyroxConfig.js
)

add_custom_command(
    OUTPUT ${ZYROX_CONFIG_DST}
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${ZYROX_CONFIG_SRC}
            ${ZYROX_CONFIG_DST}
    DEPENDS
        ${ZYROX_CONFIG_SRC}
        zyrox
    COMMENT "Copying ZyroxConfig.js"
)

add_custom_target(zyrox_config
    DEPENDS ${ZYROX_CONFIG_DST}
)

set(ZYROX_STAMP ${CMAKE_BINARY_DIR}/.zyrox_rebuild_stamp)

add_custom_command(
    OUTPUT ${ZYROX_STAMP}
    COMMAND ${CMAKE_COMMAND} -E touch ${ZYROX_STAMP}
    DEPENDS
        zyrox
        ${ZYROX_CONFIG_DST}
    COMMENT "Updating Zyrox rebuild stamp"
)

add_custom_target(zyrox_stamp
    DEPENDS ${ZYROX_STAMP}
)

add_dependencies(template
    zyrox
    zyrox_config
    zyrox_stamp
)

get_target_property(TEMPLATE_SOURCES template SOURCES)

set_source_files_properties(
    ${TEMPLATE_SOURCES}
    PROPERTIES
        OBJECT_DEPENDS ${ZYROX_STAMP}
)

target_link_options(template PRIVATE
    "-fuse-ld=/usr/bin/ld.lld"
    "-Wl,--load-pass-plugin=$<TARGET_FILE:zyrox>"
)

target_compile_options(template PRIVATE
    -flto=full
)

add_custom_command(
    TARGET template
    POST_BUILD
    COMMAND python3 ${CMAKE_SOURCE_DIR}/deps/zyrox/PyPlugin.py --in ${CMAKE_BINARY_DIR}/template --out ${CMAKE_SOURCE_DIR}/template --tables ${CMAKE_BINARY_DIR}/zyrox_tables.txt && strip ${CMAKE_SOURCE_DIR}/template
    COMMENT "Running Zyrox Python plugin after template build"
)