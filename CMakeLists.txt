cmake_minimum_required(VERSION 4.3)
project(CSC_2210_term_project)

# set the output directory for built objects.
# This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

# This assumes the SDL source is available in vendored/SDL
add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)

set(CMAKE_CXX_STANDARD 17)

add_executable(CSC_2210_term_project
        main.cpp
        Pixel.cpp
        Pixel.h
        powders/Sand.cpp
        powders/Sand.h
        solids/Rock.cpp
        solids/Rock.h
        Simulation.cpp
        Simulation.h
        liquids/Water.cpp
        liquids/Water.h
        material_states/Liquid.cpp
        material_states/Liquid.h
        material_states/Solid.cpp
        material_states/Solid.h
        material_states/Powder.cpp
        material_states/Powder.h
        material_states/ImmovableMaterial.cpp
        material_states/ImmovableMaterial.h
        immovable_materials/Steel.cpp
        immovable_materials/Steel.h
        Icon.cpp
        Icon.h
        liquids/Honey.cpp
        liquids/Honey.h
        powders/Gravel.cpp
        powders/Gravel.h
        powders/GoldPowder.cpp
        powders/GoldPowder.h
        solids/Gold.cpp
        solids/Gold.h
        powders/CopperPowder.cpp
        powders/CopperPowder.h
        powders/DiamondPowder.cpp
        powders/DiamondPowder.h
        liquids/MoltenRock.cpp
        liquids/MoltenRock.h
        liquids/Blood.cpp
        liquids/Blood.h
        Window.cpp
        Window.h
        material_states/Gas.cpp
        material_states/Gas.h
        gasses/Steam.cpp
        gasses/Steam.h
        liquids/MoltenSteel.cpp
        liquids/MoltenSteel.h
        immovable_materials/Glass.cpp
        immovable_materials/Glass.h
        powders/Coal.cpp
        powders/Coal.h
        gasses/Smoke.cpp
        gasses/Smoke.h
        solids/Ice.cpp
        solids/Ice.h
        solids/Copper.cpp
        solids/Copper.h
        liquids/MoltenCopper.cpp
        liquids/MoltenCopper.h
        liquids/MoltenGold.cpp
        liquids/MoltenGold.h
        liquids/Mimic.cpp
        liquids/Mimic.h
        gasses/MimicGas.cpp
        gasses/MimicGas.h
)

# Link to the actual SDL3 library.
target_link_libraries(CSC_2210_term_project PRIVATE SDL3::SDL3)

add_custom_command(TARGET CSC_2210_term_project POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:CSC_2210_term_project>/assets"
)