cmake_minimum_required(VERSION 3.10)
project(shiori VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Werror)
endif()

include_directories(${CMAKE_CURRENT_SOURCE_DIR})

find_package(SDL2 REQUIRED)

add_executable(shiori_pc
    platform/pc/main.cpp
    platform/pc/PcDisplay.cpp
    platform/pc/PcInput.cpp
    platform/pc/PcAudio.cpp
    platform/pc/PcTimer.cpp
    platform/pc/PcStorage.cpp
)

target_link_libraries(shiori_pc SDL2::SDL2)
