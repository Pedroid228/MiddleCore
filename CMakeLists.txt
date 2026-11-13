cmake_minimum_required(VERSION 3.23)

project(MiddleCore)

find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)

set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT MiddleCore)

add_executable(MiddleCore)

set(MC_SOURCES
    src/mc/main.cpp
    src/mc/render/Shader/Shader.cpp
    src/mc/core/String/String.cpp
    src/mc/core/Path/Path.cpp
)

set(MC_HEADERS
    src/mc/render/Shader/Shader.h
    src/mc/core/String/String.h
    src/mc/core/Path/Path.h
    src/mc/core/NativeString/NativeString.h
)

target_sources(MiddleCore PRIVATE ${MC_SOURCES} ${MC_HEADERS})

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}
             FILES ${MC_SOURCES} ${MC_HEADERS})

set_target_properties(MiddleCore PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")
target_link_libraries(MiddleCore PRIVATE glfw glad::glad)
target_include_directories(MiddleCore PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_features(MiddleCore PRIVATE cxx_std_20)

add_custom_command(TARGET MiddleCore POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:MiddleCore>/assets")