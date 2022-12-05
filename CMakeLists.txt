cmake_minimum_required(VERSION 3.8)

project(main)

find_package(sdl2 CONFIG REQUIRED)
find_package(sdl2-image CONFIG REQUIRED)

add_executable(main main.cpp "main.h" "util.cpp" "util.h" "global.h" "texture.cpp" "texture.h" "RenderWindow.cpp" "RenderWindow.h")
target_link_libraries(main PRIVATE SDL2::SDL2 SDL2::SDL2main SDL2::SDL2_image)

add_custom_command(TARGET main POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${PROJECT_SOURCE_DIR}/libs/${CMAKE_BUILD_TYPE}"
        $<TARGET_FILE_DIR:main>)

add_custom_command(TARGET main POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${PROJECT_SOURCE_DIR}/resources"
        $<TARGET_FILE_DIR:main>"/resources")