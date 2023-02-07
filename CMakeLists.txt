cmake_minimum_required(VERSION 3.8)

project(main)

find_package(SDL2 CONFIG REQUIRED)
find_package(SDL2_image CONFIG REQUIRED)
find_package(SDL2_ttf CONFIG REQUIRED)
find_package(SDL2_mixer CONFIG REQUIRED)
find_package(SDL2_net CONFIG REQUIRED)

add_executable(main main.cpp "main.h" "global.h" 
                "wrappers/util.h"           "wrappers/util.cpp" 
                "wrappers/texture.h"        "wrappers/texture.cpp" 
                "RenderWindow.h"            "RenderWindow.cpp" 
                "wrappers/LButton.h"        "wrappers/LButton.cpp" 
                "wrappers/sounds.h"         "wrappers/sounds.cpp" 
                "wrappers/timer.h"          "wrappers/timer.cpp" 
                "wrappers/LWindow.h"        "wrappers/LWindow.cpp" 
                "wrappers/pon.h"            "wrappers/pon.cpp"  
                "wrappers/text.h"           "wrappers/text.cpp" 
                "wrappers/ResultParser.h"   "wrappers/ResultParser.cpp" "wrappers/effect.h" "wrappers/effect.cpp")

target_link_libraries(main PRIVATE 
    $<TARGET_NAME_IF_EXISTS:SDL2::SDL2main>
    $<IF:$<TARGET_EXISTS:SDL2::SDL2>,SDL2::SDL2,SDL2::SDL2-static>
    $<IF:$<TARGET_EXISTS:SDL2_image::SDL2_image>,SDL2_image::SDL2_image,SDL2_image::SDL2_image-static>
    $<IF:$<TARGET_EXISTS:SDL2_ttf::SDL2_ttf>,SDL2_ttf::SDL2_ttf,SDL2_ttf::SDL2_ttf-static>
    $<IF:$<TARGET_EXISTS:SDL2_mixer::SDL2_mixer>,SDL2_mixer::SDL2_mixer,SDL2_mixer::SDL2_mixer-static>
    $<IF:$<TARGET_EXISTS:SDL2_net::SDL2_net>,SDL2_net::SDL2_net,SDL2_net::SDL2_net-static>)

add_custom_command(TARGET main POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${PROJECT_SOURCE_DIR}/libs/${CMAKE_BUILD_TYPE}"
        ${PROJECT_BINARY_DIR})

add_custom_command(TARGET main POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${PROJECT_SOURCE_DIR}/resources"
        ${PROJECT_BINARY_DIR}"/resources")

add_custom_command(TARGET main POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${PROJECT_SOURCE_DIR}/tcc"
        ${PROJECT_BINARY_DIR}"/tcc")

add_custom_command(TARGET main POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${PROJECT_SOURCE_DIR}/bat"
        ${PROJECT_BINARY_DIR})