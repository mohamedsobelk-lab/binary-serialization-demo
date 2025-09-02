cmake_minimum_required(VERSION 3.20)
project(BinarySerializationDemo)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(SerializationDemo
    Main.cpp
    LevelData.h
    TextSerializer.h
    BinarySerializer.h
)

# Enable optimizations for accurate benchmarking
if(MSVC)
    target_compile_options(SerializationDemo PRIVATE /O2)
else()
    target_compile_options(SerializationDemo PRIVATE -O3)
endif()