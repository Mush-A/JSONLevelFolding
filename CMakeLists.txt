cmake_minimum_required(VERSION 3.15)
project(JSONLevelFolding)

set(CMAKE_CXX_STANDARD 17)

# Add source files
add_library(${PROJECT_NAME} SHARED
        src/NppPluginDemo.cpp
        src/PluginDefinition.cpp
        src/PluginDefinition.h
        src/PluginInterface.h
        src/JsonFolder.h
        src/JsonFolder.cpp
)

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Set output properties
set_target_properties(${PROJECT_NAME} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
        OUTPUT_NAME "JSONLevelFolding"
)
