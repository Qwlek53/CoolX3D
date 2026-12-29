cmake_minimum_required(VERSION 3.28)
project(CoolX3D)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Audio)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(CoolX3D src/main.cpp
        src/Player.cpp
        src/Player.h
        src/Map.cpp
        src/Map.h
        src/Constants.h
        src/GameMaps.h
        src/Texture.cpp
        src/Texture.h
        src/Color.cpp
        src/Color.h
        src/Entity.cpp
        src/Entity.h
)
target_link_libraries(CoolX3D PRIVATE SFML::Graphics SFML::Audio)
target_compile_definitions(CoolX3D PRIVATE COOLX3D_ASSET_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets/tex")
