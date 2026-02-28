cmake_minimum_required(VERSION 3.20)
project(MapGenerator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Fetch SFML 2.6 automatically
include(FetchContent)
FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG        2.6.2
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(SFML)

add_executable(MapGenerator
    src/main.cpp
    src/MapGenerator.cpp
    src/MapGenerator.h
    src/MapRenderer.cpp
    src/MapRenderer.h
    src/MapData.h
    src/Random.h
)

target_include_directories(MapGenerator PRIVATE src)
target_link_libraries(MapGenerator PRIVATE sfml-graphics sfml-window sfml-system)

set_target_properties(MapGenerator PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY $<TARGET_FILE_DIR:MapGenerator>
)

# Copy resources next to the executable
add_custom_command(TARGET MapGenerator POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/resources
        $<TARGET_FILE_DIR:MapGenerator>/resources
)

# Copy SFML DLLs next to the executable on Windows
if(WIN32)
    add_custom_command(TARGET MapGenerator POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:sfml-graphics>
            $<TARGET_FILE:sfml-window>
            $<TARGET_FILE:sfml-system>
            $<TARGET_FILE_DIR:MapGenerator>
    )
endif()
