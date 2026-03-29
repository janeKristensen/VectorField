# CMakeList.txt : CMake project for VectorFieldLib, include source and define
# project specific logic here.
#

cmake_minimum_required(VERSION 3.12)
project(VectorFieldExample VERSION 1.0 LANGUAGES CXX)

set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)

# Library
add_library(VectorField SHARED
    src/VectorField.cpp
)

# Use C++20
target_compile_features(VectorField PUBLIC cxx_std_20)

# Include directories: separate build vs install
target_include_directories(VectorField
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
        D:/SFML-3.0.0/include
)


# Link SFML to the library
target_link_libraries(VectorField
    PRIVATE
        D:/SFML-3.0.0/lib/SFML-graphics-d.lib
        D:/SFML-3.0.0/lib/SFML-system-d.lib
        D:/SFML-3.0.0/lib/SFML-window-d.lib
)


install(TARGETS VectorField
        EXPORT VectorFieldTargets
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib
        RUNTIME DESTINATION bin
)

install(DIRECTORY include/ DESTINATION include)

install(EXPORT VectorFieldTargets
        FILE VectorFieldConfig.cmake
        NAMESPACE VectorField::
        DESTINATION lib/cmake/VectorField
)