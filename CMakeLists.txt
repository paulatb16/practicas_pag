cmake_minimum_required(VERSION 4.0)
project(P1)

set(CMAKE_CXX_STANDARD 20)

file( GLOB MY_FILES *.cpp ) # Código fuente de tu proyecto
file( GLOB GLAD_FILES GLAD/src/*.c ) # Código fuente de GLAD
file( GLOB IMGUI_FILES imgui/src/*.cpp ) #imgui



add_executable( ${PROJECT_NAME} ${MY_FILES}
        ${GLAD_FILES}
        Renderer.cpp
        Renderer.h
        ${IMGUI_FILES}
        gui.cpp
        gui.h
        ShaderProgram.cpp
        ShaderProgram.h
        Camara.cpp
        Camara.h
        model.cpp
        model.h
        Material.cpp
        Material.h
        Luz.cpp
        Luz.h
        lodepng/src/loadpng.cpp
        lodepng/include/lodepng.h
        texturas.cpp
        texturas.h)
target_include_directories( ${PROJECT_NAME} PUBLIC GLAD/include  imgui/include lodepng/include)

find_package(glfw3 CONFIG REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE glfw)
find_package(glm CONFIG REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE glm::glm)
find_package(assimp CONFIG REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE assimp::assimp)



