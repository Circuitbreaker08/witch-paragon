cmake_minimum_required(VERSION 4.0)
set(CMAKE_CXX_STANDARD 23)

project(main CXX)

find_package(raylib 3.0 REQUIRED)

add_executable(main
    src/main.cpp

    src/assets/assets.cpp
    src/assets/texture_list.cpp

    src/gamemanager.cpp

    src/savedata.cpp

    src/ui.cpp

    src/mapgen.cpp

    src/random.cpp

    src/entity/witch.cpp

    src/component/entity_collision.cpp
)

target_link_libraries(${PROJECT_NAME} raylib)