cmake_minimum_required(VERSION 3.20)
project(click_between_prisms CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MINGW)
    add_library(click_between_prisms SHARED src/main.cpp src/InputTimer.cpp)
    target_link_options(click_between_prisms PRIVATE
        -static -static-libgcc -static-libstdc++
    )
else()
    add_library(click_between_prisms MODULE src/main.cpp src/InputTimer.cpp)
endif()

set(PRISM_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../sdk/include" CACHE PATH
    "Path to PrismLoader's sdk/include directory")
target_include_directories(click_between_prisms PRIVATE ${PRISM_SDK_DIR})

add_custom_command(TARGET click_between_prisms POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_CURRENT_SOURCE_DIR}/mod.json
        $<TARGET_FILE_DIR:click_between_prisms>/mod.json
)
