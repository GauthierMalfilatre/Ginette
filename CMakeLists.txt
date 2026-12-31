cmake_minimum_required(VERSION 3.15)
project(gnet LANGUAGES C)

if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_CURRENT_BINARY_DIR)
    message(FATAL_ERROR "Les builds dans le dossier source sont interdits. Créez un dossier de build (ex: 'build/').")
endif()

file(GLOB_RECURSE gnet_SOURCES 
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

add_library(gnet-obj OBJECT ${gnet_SOURCES})

set_target_properties(gnet-obj PROPERTIES
    C_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
    POSITION_INDEPENDENT_CODE ON
)

target_include_directories(gnet-obj
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_options(gnet-obj PRIVATE
    -Wall
    -Wextra
    -O3
)

add_library(gnet-static STATIC $<TARGET_OBJECTS:gnet-obj>)
target_link_libraries(gnet-static PUBLIC gnet-obj) 

add_library(gnet-shared SHARED $<TARGET_OBJECTS:gnet-obj>)
target_link_libraries(gnet-shared PUBLIC gnet-obj)
target_compile_definitions(gnet-shared PRIVATE gnet_BUILD_DLL)

add_library(gnet ALIAS gnet-static)

set_target_properties(gnet-static PROPERTIES OUTPUT_NAME gnet)
set_target_properties(gnet-shared PROPERTIES OUTPUT_NAME gnet)

include(GNUInstallDirs)

install(TARGETS gnet-static gnet-shared
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/gnet
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

option(BUILD_TESTS "Build the unit tests (run them with ctest)" OFF)

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
