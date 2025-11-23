cmake_minimum_required(VERSION 3.5)

project(opengl LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(opengl main.cpp
    renderer.cpp renderer.h
    vertexarray.cpp vertexarray.h
    vertexbuffer.cpp vertexbuffer.h
    shader.cpp shader.h
    shaders/SimpleFragmentShader.fragmentshader
    shaders/SimpleVertexShader.vertexshader
    object.cpp object.h
    uvbuffer.cpp uvbuffer.h
    texture.cpp texture.h
    stb_image/stb_image.cpp
    stb_image/stb_image.h
    camera.cpp camera.h
    controls.cpp controls.h
    imgui
    terrain.h terrain.cpp
    forme.h forme.cpp
    cube.h cube.cpp
    moveformcontrol.h moveformcontrol.cpp
    game.h game.cpp
)

target_link_libraries(opengl glfw GLEW libGLEW.so libGLU.so libGL.so)
