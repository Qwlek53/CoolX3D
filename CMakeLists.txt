cmake_minimum_required(VERSION 4.4)
project(CoolX3D)

find_package(SFML 3 REQUIRED COMPONENTS Graphics)

set(CMAKE_CXX_STANDARD 20)

add_executable(CoolX3D main.cpp
        Player.cpp
        Player.h
        Map.cpp
        Map.h
        Constants.h
        GameMaps.h
        Texture.cpp
        Texture.h
)
target_link_libraries(CoolX3D PRIVATE SFML::Graphics)
