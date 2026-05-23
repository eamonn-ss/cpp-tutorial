# cmake_minimum_required(VERSION 3.15)
# project(MyDebug)

# add_executable(test_debug test.cpp)

cmake_minimum_required(VERSION 3.15)
project(MyDebug)

# add_definitions(-DDEBUG)
add_executable(test_debug test.cpp)
# 如果是 Debug 模式，添加 DEBUG 宏
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(test_debug PRIVATE DEBUG)
endif()

#[[
cmake -DCMAKE_BUILD_TYPE=Debug ..
make
./test_debug]]
