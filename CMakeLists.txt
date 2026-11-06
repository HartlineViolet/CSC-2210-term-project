cmake_minimum_required(VERSION 4.3)
project(CSC_2210_term_project)

# set the output directory for built objects.
# This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

# This assumes the SDL source is available in vendored/SDL
add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)

set(CMAKE_CXX_STANDARD 14)

add_executable(CSC_2210_term_project
        main.cpp
        Pixel.cpp
        Pixel.h
        Sand.cpp
        Sand.h
        Rock.cpp
        Rock.h
        Simulation.cpp
        Simulation.h)

# Link to the actual SDL3 library.
target_link_libraries(CSC_2210_term_project PRIVATE SDL3::SDL3)
