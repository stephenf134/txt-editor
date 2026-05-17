cmake_minimum_required(VERSION 4.2)
project(txt_editor)
set(CMAKE_CXX_STANDARD 26)

find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(Freetype REQUIRED)

find_package(X11)

file(GLOB SRC "src/*.cpp")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "/home/stephen/.local/bin/stef477/debug")
add_executable(txt_editor ${SRC} ${PROJECT_SOURCE_DIR}/extern/glad/src/glad.c)
target_include_directories(txt_editor PRIVATE ${PROJECT_SOURCE_DIR}/extern/glad/include ${PROJECT_SOURCE_DIR}/include /usr/include/freetype2)
if(X11_FOUND)
    target_link_libraries(txt_editor ${X11_LIBRARIES} glfw OpenGL::GL Freetype::Freetype)
    target_compile_definitions(txt_editor PUBLIC __LNX__X11)
endif()