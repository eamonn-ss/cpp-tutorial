# 1
# cmake_minimum_required(VERSION 3.10)
# project(MyApp VERSION 1.0 DESCRIPTION "My first program" LANGUAGES CXX)
# add_executable(app add.cpp div.cpp main.cpp mult.cpp sub.cpp)

# 2
# cmake_minimum_required(VERSION 3.10)
# project(MyApp VERSION 1.0 DESCRIPTION "My first program" LANGUAGES CXX)
# add_executable(app add.cpp div.cpp main.cpp mult.cpp sub.cpp)
#一个 CMakeLists.txt 中可以有多个 add_executable() 语句，
#这正是 CMake 支持多程序（多入口）项目的常用方式之一
# add_executable(test_app test_add.cpp add.cpp)

# 3
# cmake_minimum_required(VERSION 3.10)
# project(MyApp VERSION 1.0 DESCRIPTION "My first program" LANGUAGES CXX)
# # add_executable(app add.cpp div.cpp main.cpp mult.cpp sub.cpp)
# # 上述生成可执行文件中的源文件太长，可以将其放入到一个变量中
# set(SRC_LIST main.cpp add.cpp div.cpp mult.cpp sub.cpp)
# # set(EXECUTABLE_OUTPUT_PATH /home/ss/git/c++/aa) # 设置所有可执行文件输出目录，老版
# set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
# set(CMAKE_CXX_STANDARD 11)
# add_executable(app ${SRC_LIST})

# 4
# cmake_minimum_required(VERSION 3.10)
# project(MyApp VERSION 1.0 DESCRIPTION "My first program" LANGUAGES CXX)
# # 通过搜索，配置源文件
# aux_source_directory(${PROJECT_SOURCE_DIR} SRC_LIST ) #老版
# set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
# set(CMAKE_CXX_STANDARD 11)
# add_executable(app ${SRC_LIST})

# 5
# cmake_minimum_required(VERSION 3.10)
# project(MyApp VERSION 1.0 DESCRIPTION "My first program" LANGUAGES CXX)
# # 通过搜索，查找当前目录下所有 .cpp 文件
# file(GLOB SRC_LIST ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)
# set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
# set(CMAKE_CXX_STANDARD 11)
# add_executable(app ${SRC_LIST})

# 6
cmake_minimum_required(VERSION 3.10)
project(MyApp VERSION 1.0 DESCRIPTION "My first program" LANGUAGES CXX)
# 通过搜索，查找当前目录下所有 .cpp 文件
file(GLOB SRC_LIST ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)
# set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
include_directories(${PROJECT_SOURCE_DIR}/include())
set(CMAKE_CXX_STANDARD 11)
# 设置动态库/静态库生成路径
# set(LIBRARY_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/lib)
link_libraries(calc)
message(111111111)
link_directories(${CMAKE_CURRENT_SOURCE_DIR}/lib2)
message("1111111111111")
add_executable(app ${SRC_LIST})
message(WARNING " CURRENT_BINARY_DIR IS ${CMAKE_CURRENT_BINARY_DIR}")
target_link_libraries(app calc)
# add_library(calc SHARED ${SRC_LIST})
# add_library(calc STATIC ${SRC_LIST})


# cmake_minimum_required(VERSION 3.10)
# project(myapp)
# # 正确设置源文件列表，注意没有逗号
# set(SRC_FILES add.cpp div.cpp main.cpp mult.cpp sub.cpp)

# # 使用变量名构建可执行文件
# add_executable(myapp ${SRC_FILES})
