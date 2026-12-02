cmake_minimum_required(VERSION 4.0.0)
set(CMAKE_C_STANDARD 23)

project(hello)

set(target ${PROJECT_NAME})
set(bin_dir ${PROJECT_SOURCE_DIR}/bin)
set(lib_dir ${PROJECT_SOURCE_DIR}/lib)
set(res_dir ${PROJECT_SOURCE_DIR}/res)
set(src_dir ${PROJECT_SOURCE_DIR}/src)

set(
    src_files
    ${src_dir}/main.c
    ${src_dir}/dispatcher.c
    ${src_dir}/dispatcher.h
    ${src_dir}/file.c
    ${src_dir}/file.h
    ${src_dir}/game.c
    ${src_dir}/game.h
    ${src_dir}/game_loop.c
    ${src_dir}/game_loop.h
    ${src_dir}/keyboard.c
    ${src_dir}/keyboard.h
    ${src_dir}/metrics.c
    ${src_dir}/metrics.h
    ${src_dir}/numbers.h
    ${src_dir}/opengl.c
    ${src_dir}/opengl.h
    ${src_dir}/renderer.c
    ${src_dir}/renderer.h
    ${src_dir}/scene.c
    ${src_dir}/scene.h
    ${src_dir}/shader.c
    ${src_dir}/shader.h
    ${src_dir}/time.c
    ${src_dir}/time.h
    ${src_dir}/window.c
    ${src_dir}/window.h
    ${src_dir}/window_events.h
)

add_executable(${target} ${src_files})

set_target_properties(
    ${target}
    PROPERTIES
    RUNTIME_OUTPUT_NAME ${target}
    RUNTIME_OUTPUT_DIRECTORY ${bin_dir}
    RUNTIME_OUTPUT_DIRECTORY_DEBUG ${bin_dir}/debug
    RUNTIME_OUTPUT_DIRECTORY_RELEASE ${bin_dir}/release
)

target_compile_definitions(${target} PRIVATE RES_DIR="${res_dir}")

include(FetchContent)

# GLAD
set(glad_dir "${lib_dir}/glad_v2.0.3")
add_library("glad" STATIC "${glad_dir}/src/gl.c")
target_include_directories(glad PUBLIC "${glad_dir}/include")
target_link_libraries(glad PUBLIC ${CMAKE_DL_LIBS})
target_link_libraries(${target} PRIVATE glad)

# GLFW
set(GLFW_INSTALL OFF CACHE INTERNAL "Generate installation target")
set(GLFW_BUILD_DOCS OFF CACHE INTERNAL "Build the GLFW documentation")
set(GLFW_BUILD_TESTS OFF CACHE INTERNAL "Build the GLFW test programs")
set(GLFW_BUILD_EXAMPLES OFF CACHE INTERNAL "Build the GLFW example programs")
FetchContent_Declare(
    "glfw"
    GIT_REPOSITORY "https://github.com/glfw/glfw"
    GIT_TAG "3.4"
)
FetchContent_MakeAvailable("glfw")
target_link_libraries("${target}" PRIVATE "glfw")

