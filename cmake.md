# cmake 教程

## cmake概述

CMake 是一个项目构建工具，并且是跨平台的。关于项目构建我们所熟知的还有Makefile（通过 make 命令进行项目的构建），大多是IDE软件都集成了make，比如：VS 的 nmake、linux 下的 GNU make、Qt 的 qmake等，如果自己动手写 makefile，会发现，makefile 通常依赖于当前的编译平台，而且编写 makefile 的工作量比较大，解决依赖关系时也容易出错。

而 CMake 恰好能解决上述问题， 其允许开发者指定整个工程的编译流程，在根据编译平台，自动生成本地化的Makefile和工程文件，最后用户只需make编译即可，所以可以把CMake看成一款自动生成 Makefile的工具，

CMake的作用之后，再来总结一下它的优点：跨平台，能够管理大型项目，简化编译构建过程和编译过程，可扩展：可以为 cmake 编写特定功能的模块，扩充 cmake 功能

## cmake使用

 使用 build/ 目录构建（out-of-source build）

cmake文件结构和基本语法：
- cmake中的命令名，命令大小写不敏感，不区分大小写（但统一风格更好），以下写法都有效、等价：
  ```te
  cmake_minimum_required(VERSION 3.10)
  CMAKE_MINIMUM_REQUIRED(VERSION 3.10)
  CMake_Minimum_Required(VERSION 3.10)
  ```

- 关键字参数（如 VERSION）推荐使用大写，但不是必须。
  ```te
  cmake_minimum_required(VERSION 3.10)
  cmake_minimum_required(version 3.10)
  ```
但是官方文档、CMake 社区和主流项目都推荐你用大写写关键字（如 VERSION），原因：更清晰,更统一,避免因为手误在某些老旧工具链中出现问题
官方惯例统一为全小写命令 + 全大写关键字

- 变量名	全大写或统一前缀命名（如 CMAKE_, MYPROJECT_）	便于区分系统变量与用户变量

- 字符串列表	空格分隔（不要逗号）	CMake 使用空格分隔多个项

- 使用 set() 设置变量，空格分隔

- 使用 option() 提供用户可配置开关，布尔值建议使用 ON / OFF

- 使用 空格缩进（推荐 2 或 4 格），括号后不加空格，如：if(...) 而不是 if (...)，每条指令建议占一行，尽量不要混用旧式命令（如 include_directories()）与现代写法（如 target_include_directories()）

- 项目名/目标名	建议使用 CamelCase	可读性强，通用风格（如 MyApp）

## 编译流程

- .h 文件（头文件）本身不参与编译，它们只是在编译 .cpp 文件时通过 #include 被包含进来，最终作为一部分一起编译。

- 预处理（预编译）：展开 #include 的头文件内容，相当于把 add.h 的声明“复制粘贴”进来

- 编译：将预处理后的 .cpp 文件编译成 .o（对象文件）

- 链接：将所有 .o 文件合并，并处理函数调用、符号引用，生成最终可执行文件

- .h 文件本身没有实现	它们通常只包含函数声明、类声明、宏定义、模板定义等

- 被 .cpp 文件 #include	编译器会在编译 .cpp 时将 .h 的内容“插入”进去

- 不能单独编译 .h	编译 .h 会因没有 main() 或上下文而报错

## cmake注释

1. 注释行：使用`#`进行，行注释

2. 注释块：使用`#[[]]`

## 基础指令
1. 指定cmake的最低版本要求,必须在 CMakeLists.txt 文件的开头定义此命令。

    `cmake_minimum_required(VERSION <version>)`

    `cmake_minimum_required(VERSION 3.10 )`

2. 定义项目的名称以及支持的编程语言（如 C++、C 等）。语言部分是可选的。

    `project(<project_name> [<language>...])`

    `project(MyProject LANGUAGE cxx)`
    ```te
    project(<PROJECT-NAME>
          [VERSION <major>[.<minor>[.<patch>[.<tweak>]]]]
          [DESCRIPTION <project-description-string>]
          [HOMEPAGE_URL <url-string>]
          [LANGUAGES <language-name>...])
    ```

    参数关键字的顺序不要改变

3. 用于创建可执行文件。target_name 是生成的可执行文件名，source_files 是源文件的列表,源文件名可以是一个也可以是多个，如有多个可用空格或;间隔。编译器会逐个独立编译每个 .cpp 文件生成对象文件（.o 或 .obj），然后链接器将它们一起链接。最好把 main.cpp 放在第一位，作为项目入口文件，可读性好（约定俗成，不是语法要求）

    `add_executable(<target_name> <source_files>)`

    `add_executable(MyExecutable main.cpp utils.cpp)`

    项目中多个 .cpp 文件可以定义类、函数、模块等，但只能有一个 .cpp 文件定义 int main(),其他 .cpp 文件中只能定义普通函数

    main() 是 C++ 程序的入口点（entry point），编译器会把所有 .cpp 文件分别编译，再统一链接

    如果多个 .cpp 文件中都定义了 main()，链接器就不知道程序该从哪开始执行，会报错：multiple definitions of main()

    如果你有多个 main()（比如多个测试文件），可以这样做，每个目标（可执行文件）对应一个 main()，互不冲突。

## 变量设置

1. 定义变量：定义变量并为其赋值。`set(<variable> <value>)`
`set(MY_VARIABLE "Hello, CMake!")`

2. 指定使用c++标准

    ```te
    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)
    ```

    | 语句                            | 说明                                        |
    | ----------------------------- | ----------------------------------------- |
    | `CMAKE_CXX_STANDARD`          | 指定使用的 C++ 标准版本（如 11、14、17、20、23）          |
    | `CMAKE_CXX_STANDARD_REQUIRED` | 强制使用指定版本，**不能自动降级**                       |
    | `CMAKE_CXX_EXTENSIONS`        | 是否启用编译器扩展（如 GNU 扩展），一般建议设为 `OFF` 以保持标准兼容性 |


3. 通过设置变量来指定编译生成的输出文件路径，包括：可执行文件（add_executable），静态/动态库（add_library）

    设置 可执行文件 输出路径：`set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)`，所有通过 add_executable(...) 创建的可执行文件会放到 build/bin/ 目录下

    设置 静态库/动态库 输出路径：
    ```te 
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)  # 静态库 .a
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)  # 动态库 .so/.dll
    ```

    为不同目标单独设置输出路径：`set_target_properties(MyApp PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/custom_bin
    )`

    由于可执行程序是基于 cmake 命令生成的 makefile 文件然后再执行 make 命令得到的，所以如果此处指定可执行程序生成路径的时候使用的是相对路径 ./xxx/xxx，那么这个路径中的 ./ 对应的就是 makefile 文件所在的那个目录。

    | 变量名                              | 用途                          |
    | -------------------------------- | --------------------------- |
    | `CMAKE_RUNTIME_OUTPUT_DIRECTORY` | 可执行文件 `.exe`, `.out`, 无扩展   |
    | `CMAKE_LIBRARY_OUTPUT_DIRECTORY` | 动态库 `.so`, `.dll`, `.dylib` |
    | `CMAKE_ARCHIVE_OUTPUT_DIRECTORY` | 静态库 `.a`, `.lib`            |

3. aux_source_directory() 是 CMake 中一个用于收集某个目录下所有源文件 的命令。它非常简单直接，但在 现代 CMake 项目中已经不推荐使用，主要因为它的行为不够明确，不利于模块化和构建管理。

    `aux_source_directory(<dir> <variable>)`，`<dir>`：你要收集 .cpp 或 .c 源文件的目录，

    `<variable>`：保存收集到的源文件路径的变量名

    ```te
    aux_source_directory(src SOURCES)

    add_executable(MyApp ${SOURCES})
    ```

  不显式, 不支持递归子目录, 不利于模块化,不兼容 IDE 显示源码树

## 包含头文件

在标准和现代 C++ 项目中，通常会将 .h 或 .hpp 头文件集中放在一个 include/ 文件夹下，而源文件（.cpp）放在 src/ 中。头文件 (.h/.hpp) —— 对外公开接口，源码文件 (.cpp) —— 实现逻辑，build/ 构建目录

- `#include "head.h"	当前目录 → -I 指定路径`

- `#include <head.h>	只搜索系统路径（/usr/include 等）`

- include/mylib/xxx.h 结构，这是一种标准的头文件组织方式，所有头文件都放在 include/ 目录下，nclude/ 下面再加一层子目录（如 mylib/），子目录名称通常与项目名、库名、命名空间名一致

- 命名空间隔离 → 防止头文件名冲突，在大型项目或使用多个库时，常见文件名如 utils.h, math.h, log.h 很容易撞名。

- 加子目录，明确归属，这个 math.h 是你自己库 mylib 提供的，不是 <cmath> 或其他库的。  

1. 为编译器添加头文件搜索路径。`include_directories(<dir>)`
`include_directories(${PROJECT_SOURCE_DIR}/include)`

## 库文件

库文件是一组已编译好的可重用函数或类的集合，供其他程序链接调用，而不是直接运行。

库文件 vs 可执行文件

| 类型    | 是否能直接运行 | 作用                   |
| ----- | ------- | -------------------- |
| 可执行文件 | ✅ 可以    | 用户运行的程序（如 `main` 程序） |
| 库文件   | ❌ 不可以   | 提供功能供其他程序调用          |

常见的库文件类型（按格式）

| 类型        | 扩展名                                          | 平台   | 说明           |
| --------- | -------------------------------------------- | ---- | ------------ |
| 静态库       | `.a`（Linux）/`.lib`（Windows）                  | 所有平台 | 编译时直接打包进最终程序 |
| 动态库 / 共享库 | `.so`（Linux）/`.dll`（Windows）/`.dylib`（macOS） | 所有平台 | 编译时引用，运行时加载  |

- 库文件怎么来的

  一般步骤：

  你写了一些功能函数的 .cpp / .h 文件

  创建方式：用 add_library() 编译成静态库或动态库

  使用方式：用 target_link_libraries() 把它链接到其他可执行文件中使用

静态库 vs 动态库

| 对比项     | 静态库（.a/.lib） | 动态库（.so/.dll）            |
| ------- | ------------ | ------------------------ |
| 链接方式    | 编译时打包进可执行程序  | 编译时引用，运行时动态加载            |
| 可执行文件大小 | 大（包含库内容）     | 小（不包含库内容）                |
| 运行时依赖   | 无            | 需要系统找到对应 `.so`/`.dll` 文件 |
| 更新方式    | 更新需重新编译整个程序  | 可以独立更新库文件                |

有些时候我们编写的源代码并不需要将他们编译生成可执行程序，而是生成一些静态库或动态库提供给第三方使用

1. add_library() 是 CMake 中用于**定义并构建一个库（静态库或动态库）**的命令。
你可以用它创建 .a（静态库）或 .so/.dll（动态库）文件，然后通过 target_link_libraries() 将其链接到其他程序中。

`add_library(<name> [STATIC | SHARED | MODULE] <source1> <source2> ...)`

| 参数         | 说明                                   |
| ---------- | ------------------------------------ |
| `<name>`   | 库的名称（不要带前缀 `lib`，CMake 会自动加）         |
| `STATIC`   | 生成 **静态库**（`.a`、`.lib`）              |
| `SHARED`   | 生成 **动态库**（`.so`、`.dll`）             |
| `MODULE`   | 生成 **插件模块库**（不参与链接，动态加载）             |
| `<source>` | 源文件列表（`.cpp`, `.c`, `.cc`, `.cxx` 等） |

如果不指定 STATIC/SHARED，`add_library(MyLib math/add.cpp)`，会使用默认行为：

如果使用 cmake -DBUILD_SHARED_LIBS=ON → 生成动态库，如果使用 cmake -DBUILD_SHARED_LIBS=OFF → 生成静态库

2. LIBRARY_OUTPUT_PATH 是 CMake 中一个 历史变量，用于设置库文件（静态库 .a、动态库 .so）的输出路径。不过，它属于 旧式用法，现代 CMake 已不推荐使用

- `set(LIBRARY_OUTPUT_PATH ${CMAKE_BINARY_DIR}/lib)`,表示：把 add_library() 构建出的 .so / .a 等库文件放到 build/lib/ 下。

- `set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)`现代替代变量（推荐）

也可以单独为 Debug/Release 设置
```te
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/lib/Debug)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/lib/Release)
```

- 针对单个库目标设置输出路径

```te
add_library(MyLib STATIC add.cpp)

set_target_properties(MyLib PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib  # 静态库（.a）
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib  # 动态库（.so/.dll）
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin  # 可执行（仅适用于 .dll 的导出程序）
)
```

- link_libraries() 是 CMake 中的命令，用于设置当前目录下所有 target 默认链接的库（作用域是当前 CMakeLists.txt 文件及其子作用域）。

`link_libraries(lib1 lib2 ...)`全局影响当前目录之后定义的所有 add_executable() / add_library() 生成的目标,不推荐用于大项目或模块化项目中，因为链接关系不明确

- target_link_libraries()（现代 CMake）

```te
add_executable(main main.cpp)
target_link_libraries(main PRIVATE m pthread MyLib)
```

- `link_directories(<dir1> <dir2> ...)`

这些目录中应该包含目标链接的静态库或动态库文件（例如 libmylib.a, libmylib.so）

然后可以通过 target_link_libraries() 使用库名（不带前缀和后缀）链接这些库

## 包含库文件

在编写程序的过程中，可能会用到一些系统提供的动态库或者自己制作出的动态库或者静态库文件，cmake中也为我们提供了相关的加载动态库的命令。

1. 指定要链接到目标的库文件。

    `target_link_libraries(<target> [<keyword>] <library>...)`

    `target_link_libraries(MyApp MyLibrary)`

    ```te
    <target>：你要链接库的目标（由 add_executable 或 add_library 定义）

    <keyword>：可选，指定链接库对其他目标的可见性

    <library>：要链接的库名或目标名（可是系统库、外部库、或其他 CMake target）
    ```

    | 关键词         | 含义                                |
    | ----------- | --------------------------------- |
    | `PRIVATE`   | 库**仅当前目标使用**，不会传播给依赖它的其他目标        |
    | `PUBLIC`    | 库被当前目标使用，**也传播给依赖当前目标的其他目标**      |
    | `INTERFACE` | 当前目标**本身不需要**链接这些库，但**依赖它的目标会需要** |

## 自定义宏

- add_definitions() 的用法（旧式，作用于全局）

1. CMakeLists.txt

```te
cmake_minimum_required(VERSION 3.15)
project(MyApp)

add_definitions(-DDEBUG)  # 全局定义 DEBUG 宏

add_executable(main_exec main.cpp)
```

2. main.cpp

```te
#include <iostream>

int main() {
#ifdef DEBUG
    std::cout << "Debug mode ON\n";
#endif
    std::cout << "Hello, world!\n";
    return 0;
}
```

3. target_compile_definitions()（现代推荐）

```te
cmake_minimum_required(VERSION 3.15)
project(MyApp)

add_executable(main_exec main.cpp)

# 只为 main_exec 添加 DEBUG 宏
target_compile_definitions(main_exec PRIVATE DEBUG)
```

4. 对比

| 特性               | `add_definitions()` | `target_compile_definitions()`    |
| ---------------- | ------------------- | --------------------------------- |
| 是否推荐             | ❌ 不推荐（老写法）          | ✅ 推荐（现代写法）                        |
| 控制粒度             | 全局影响                | 每个目标单独控制                          |
| 是否 IDE 友好        | 否                   | 是（IDE 中目标设置更明确）                   |
| 支持作用域（PRIVATE 等） | 否                   | ✅ 支持 PUBLIC / PRIVATE / INTERFACE |
| CMake 最低版本要求     | 很老版本也支持             | CMake ≥ 2.8.12（已广泛支持）             |


## 构建项目时查找和配置外部依赖库

1. `find_package(<PackageName> [version] [REQUIRED] [COMPONENTS components...])`

    | 参数              | 说明                                     |
    | --------------- | -------------------------------------- |
    | `<PackageName>` | 要查找的库名称（如 `OpenCV`、`Boost`、`rclcpp` 等） |
    | `version`       | 可选，指定希望找到的版本                           |
    | `REQUIRED`      | 如果找不到该库则停止构建，并报错                       |
    | `COMPONENTS`    | 指定要查找的库组件（例如 Boost 的特定子库）              |


    | 查找内容      | 路径来源                                        | 返回变量                             |
    | --------- | ------------------------------------------- | -------------------------------- |
    | Config 文件 | `/usr/lib/cmake/...`、`${CMAKE_PREFIX_PATH}` | `_FOUND`、`_INCLUDE_DIRS`、`_LIBS` |
    | Find 模块   | `/usr/share/cmake-*/Modules/FindXXX.cmake`  | 同上（由 Find 模块定义）                  |
    | 自定义查找路径   | `CMAKE_PREFIX_PATH`                         | 手动设置优先级                          |



8. 为链接器添加库文件的搜索路径。`link_directories(<dir>)`
`link_directories(${PROJECT_SOURCE_DIR}/lib)`


10. 设置编译器的标志，例如优化选项或警告选项。`set(CMAKE_CXX_FLAGS "<flags>")`
`set(CMAKE_CXX_FLAGS "-Wall -O2")`

11. 为项目添加编译选项。`add_compile_options(<options>)`
`add_compile_options(-Wall)`

12. 条件语句 (if, elseif, else, endif 命令)
```te
if(expression)
  # Commands
elseif(expression)
  # Commands
else()
  # Commands
endif()
```
13. 自定义命令 (add_custom_command 命令)
```te
add_custom_command(
   TARGET target
   PRE_BUILD | PRE_LINK | POST_BUILD
   COMMAND command1 [ARGS] [WORKING_DIRECTORY dir]
   [COMMAND command2 [ARGS]]
   [DEPENDS [depend1 [depend2 ...]]]
   [COMMENT comment]
   [VERBATIM]
)
```

## 文件搜索

- 如果一个项目里边的源文件很多，在编写CMakeLists.txt文件的时候不可能将项目目录的各个文件一一罗列出来，这样太麻烦也不现实。所以，在CMake中为我们提供了搜索文件的命令，可以使用aux_source_directory命令或者file命令

1. aux_source_directory() 是 CMake 中的一个命令，用于自动收集指定目录下的源文件，并将它们添加到变量中。这个命令常用于动态地查找某个目录中的所有源代码文件，并将它们作为源文件传递给 add_executable() 或 add_library() 等命令。

    `aux_source_directory(<dir> <variable>)`,`<dir>`：指定需要查找源文件的目录。`<variable>`：`指定将收集到的源文件存储的变量名。

    aux_source_directory() 会遍历指定目录 `<dir>`，收集该目录下的所有 .cpp（或 .c）源文件，然后将这些文件存储到指定的变量 `<variable>` 中。

    然后，你可以将这个变量传递给 add_executable() 或 add_library() 来创建可执行文件或库。

    限制：

    文件类型：aux_source_directory() 仅收集 .c 和 .cpp 文件，不会自动收集其他类型的文件（如 .h、.hpp）。

    子目录：aux_source_directory() 不会递归地查找子目录。如果需要查找子目录中的源文件，你需要手动使用 add_subdirectory() 或额外调用 aux_source_directory()。

2. file() 命令是一个非常强大的工具，用于对文件进行各种操作，如查找、读取、写入、修改、处理路径等。它支持多种操作，可以帮助你在 CMake 中处理文件和目录。特别是在需要动态收集文件（如源文件或头文件）时，file() 命令是一个非常有用的工具。

`file(<operation> <args...>)`,`<operation>`：指定要执行的操作，常见的操作包括 GLOB、GLOB_RECURSE、READ、WRITE、REMOVE 等。`<args...>`：根据操作类型的不同，提供不同的参数。

    -. GLOB：收集文件（不递归）:GLOB 用于收集指定路径下的文件（不递归子目录）。你可以使用通配符 * 来匹配文件名。
    `file(GLOB <variable> <path> <file_pattern>)`,`<variable>`：存储文件路径的变量。`<path>`：文件所在的目录路径。`<file_pattern>`：文件名的模式，可以使用通配符（例如 *.cpp）。
    eg: 收集 src/ 目录下所有的 .cpp 文件，
    ```te
    file(GLOB SOURCES "src/*.cpp")
    add_executable(MyApp ${SOURCES})
    ```

    2. GLOB_RECURSE：递归收集文件,GLOB_RECURSE 类似于 GLOB，但它会递归地查找子目录中的文件。非常适用于需要收集多个子目录中的文件的情况。
    `file(GLOB_RECURSE <variable> <path> <file_pattern>)`,
    eg: 收集 src/ 及其子目录下所有的 .cpp 文件：
    ```te
    file(GLOB_RECURSE SOURCES "src/*.cpp")
    add_executable(MyApp ${SOURCES})
    ```

    3. READ：读取文件内容,READ 用于读取文件的内容并将其存储到变量中。
    `file(READ <filename> <variable>)`,`<filename>`：要读取的文件路径。`<variable>`：将文件内容存储到的变量。
    eg:读取 version.txt 文件的内容并将其存储到 VERSION 变量中：
    ```te
    file(READ "version.txt" VERSION)
    message("Version: ${VERSION}")
    ```

    4. WRITE：写入文件内容,WRITE 用于将文本写入到文件。如果文件不存在，会自动创建文件。
    `file(WRITE <filename> <content>)`,`<filename>`：要写入的文件路径。`<content>`：要写入的文本内容。
    eg:将文本 "Hello, CMake!" 写入到 hello.txt 文件：
    ```te
    file(WRITE "hello.txt" "Hello, CMake!")
    ```

    5.  APPEND：追加内容到文件,APPEND 用于将文本内容追加到现有文件的末尾。如果文件不存在，将会创建文件。
    `file(APPEND <filename> <content>)`:将文本 "Another line" 追加到 hello.txt 文件的末尾：
    `file(APPEND "hello.txt" "Another line\n")`

    6. REMOVE：删除文件或目录,REMOVE 用于删除文件或目录。如果是目录，目录必须为空才能被删除。
    `file(REMOVE <filename_or_directory>...)`,删除 temp.txt 文件：
    `file(REMOVE "temp.txt")`,删除整个目录（如果目录为空）`file(REMOVE "empty_directory")`

    7. RENAME：重命名文件或目录
    `file(RENAME <old_name> <new_name>)`
    将 old_file.txt 重命名为 new_file.txt：`file(RENAME "old_file.txt" "new_file.txt")`

    8. MAKE_DIRECTORY：创建目录
    MAKE_DIRECTORY 用于创建一个或多个目录。如果目录已经存在，CMake 会忽略它。
    `file(MAKE_DIRECTORY <directory>...)`

## 日志

1. `message(<mode> "输出内容")`,`<mode>` 是可选的日志级别。"输出内容" 是要打印的字符串信息。

2. 日志级别

    | 模式               | 说明                                                                     |
    | ---------------- | ---------------------------------------------------------------------- |
    | `STATUS`         | ✅ **正常信息**，默认显示在终端中，前面会有 `--` 前缀（推荐日常使用）                               |
    | `WARNING`        | ⚠️ 警告信息，通常表示配置中可能有问题，但不终止构建                                            |
    | `AUTHOR_WARNING` | 👨‍💻 类似于 `WARNING`，仅当 `CMAKE_SUPPRESS_DEVELOPER_WARNINGS` 为 `OFF` 时显示 |
    | `SEND_ERROR`     | ❌ 报错信息，但不会停止配置过程；生成仍继续                                                 |
    | `FATAL_ERROR`    | ⛔ 严重错误，**立即中止**配置流程                                                    |
    | `DEPRECATION`    | 📛 用于输出弃用功能的警告（从 CMake 3.0 起）                                          |
    | *无模式参数*          | 默认等价于 `NOTICE`（CMake ≥ 3.15）或标准输出（旧版本）                                 |


## 变量操作

1. 追加：项目中的源文件并不一定都在同一个目录中，但是这些源文件最终却需要一起进行编译来生成最终的可执行文件或者库文件。如果我们通过file命令对各个目录下的源文件进行搜索，最后还需要做一个字符串拼接的操作，关于字符串拼接可以使用set命令也可以使用list命令。

```te

cmake_minimum_required(VERSION 3.0)
project(TEST)
set(TEMP "hello,world")
file(GLOB SRC_1 ${PROJECT_SOURCE_DIR}/src1/*.cpp)
file(GLOB SRC_2 ${PROJECT_SOURCE_DIR}/src2/*.cpp)
# 追加(拼接)
set(SRC_1 ${SRC_1} ${SRC_2} ${TEMP})
message(STATUS "message: ${SRC_1}")
```
## list基本语法

1. list() 命令用于操作列表变量。CMake 中的列表是通过用分号 ; 分隔的一串字符串来实现的。`list(<操作> <list_name> [参数...])`，`<操作>`：你要执行的操作（如 APPEND、INSERT 等）

`<list_name>`：你要操作的列表变量名（不要加 $）,`[参数...]`：根据操作不同而变化

2. 常见操作

| 操作                       | 说明                                                  | 示例                                                  |
| ------------------------ | --------------------------------------------------- | --------------------------------------------------- |
| `APPEND`                 | 向列表尾部追加一个或多个元素                                      | `list(APPEND MY_LIST x y)`                          |
| `INSERT`                 | 在指定位置插入元素                                           | `list(INSERT MY_LIST 1 hello)`                      |
| `REMOVE_ITEM`            | 移除匹配的元素（按值）                                         | `list(REMOVE_ITEM MY_LIST b)`                       |
| `REMOVE_AT`              | 按索引移除元素                                             | `list(REMOVE_AT MY_LIST 2)`                         |
| `REMOVE_DUPLICATES`      | 移除重复项（只保留第一次出现的）                                    | `list(REMOVE_DUPLICATES MY_LIST)`                   |
| `REVERSE`                | 反转列表                                                | `list(REVERSE MY_LIST)`                             |
| `LENGTH`                 | 获取列表长度，结果存入变量                                       | `list(LENGTH MY_LIST my_length)`                    |
| `GET`                    | 通过索引获取元素，支持多个索引                                     | `list(GET MY_LIST 0 first_element)`                 |
| `FIND`                   | 查找元素第一次出现的索引，找不到返回 `-1`                             | `list(FIND MY_LIST apple idx)`                      |
| `SORT`                   | 排序（默认按字典顺序）                                         | `list(SORT MY_LIST)`                                |
| `POP_BACK` / `POP_FRONT` | 移除并返回最后 / 第一个元素（CMake ≥ 3.15）                       | `list(POP_BACK MY_LIST LAST)`                       |
| `PREPEND`                | 向前插入元素（CMake ≥ 3.15）                                | `list(PREPEND MY_LIST start)`                       |
| `JOIN`                   | 使用分隔符将列表合并成一个字符串（CMake ≥ 3.12）                      | `list(JOIN MY_LIST "," JOINED)`                     |
| `TRANSFORM`              | 转换内容，如 TOUPPER、TOLOWER、APPEND、PREPEND（CMake ≥ 3.12） | `list(TRANSFORM MY_LIST TOUPPER OUTPUT_VARIABLE U)` |

3. eg：

```te
cmake_minimum_required(VERSION 3.15)
project(ListDemo)

# 设置初始列表
set(FRUITS apple banana orange)

# 追加元素
list(APPEND FRUITS mango watermelon)

# 插入到第2个位置（索引从0开始）
list(INSERT FRUITS 2 kiwi)

# 删除元素（按值）
list(REMOVE_ITEM FRUITS banana)

# 删除第一个元素（按位置）
list(REMOVE_AT FRUITS 0)

# 去重
list(REMOVE_DUPLICATES FRUITS)

# 获取长度
list(LENGTH FRUITS FRUIT_COUNT)
message(STATUS "水果数量：${FRUIT_COUNT}")

# 获取第一个元素
list(GET FRUITS 0 FIRST_FRUIT)
message(STATUS "第一个水果是：${FIRST_FRUIT}")

# 查找元素位置
list(FIND FRUITS mango MANGO_IDX)
message(STATUS "芒果的位置是：${MANGO_IDX}")

# 排序
list(SORT FRUITS)
message(STATUS "排序后：${FRUITS}")

# 连接成字符串
list(JOIN FRUITS ", " FRUIT_STRING)
message(STATUS "所有水果：${FRUIT_STRING}")

# 转大写
list(TRANSFORM FRUITS TOUPPER OUTPUT_VARIABLE UPPER_FRUITS)
message(STATUS "大写水果：${UPPER_FRUITS}")
```

## 嵌套的 CMake（Nested CMake）

在主工程的 CMakeLists.txt 中通过 add_subdirectory() 把一个或多个子模块（子文件夹）包含进主项目中构建。

```te
MyProject/
├── CMakeLists.txt           # 顶层 CMake 文件
├── main.cpp
├── math/
│   ├── CMakeLists.txt       # 子模块 CMake
│   ├── add.cpp
│   └── add.h
└── io/
    ├── CMakeLists.txt       # 另一个子模块
    ├── io.cpp
    └── io.h
```
```te
cmake_minimum_required(VERSION 3.10)
project(MyProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加子模块目录
add_subdirectory(math)
add_subdirectory(io)

# 可执行文件
add_executable(MyApp main.cpp)

# 链接子模块
target_link_libraries(MyApp PRIVATE MathLib IOLib)
```
子模块 math/CMakeLists.txt

```te
add_library(MathLib STATIC add.cpp)
target_include_directories(MathLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
```
 target_include_directories(... PUBLIC ...) 是为了让主程序能 #include "add.h"

 子模块 io/CMakeLists.txt
 ```te
add_library(IOLib STATIC io.cpp)
target_include_directories(IOLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
```

## 条件判断

条件判断其语法：

```
if(<condition>)
  <commands>
elseif(<condition>) # 可选快, 可以重复
  <commands>
else()              # 可选快
  <commands>
endif()
```

```te
| 类别     | 表达式示例                                | 含义说明                          |
| ------ | ------------------------------------ | ----------------------------- |
| 布尔变量判断 | `if(USE_FEATURE)`                    | 如果为 `ON`, `TRUE`, `1`，则为真     |
| 否定判断   | `if(NOT USE_GPU)`                    | 如果为假则进入                       |
| 变量是否定义 | `if(DEFINED MY_VAR)`                 | 判断变量是否通过 `set()` 定义过          |
| 字符串相等  | `if(VAR STREQUAL "value")`           | 字符串完全相等                       |
| 字符串不等  | `if(NOT VAR STREQUAL "value")`       | 字符串不相等                        |
| 字典序比较  | `if(VAR STRLESS "b")` / `STRGREATER` | 字符串字典序比较                      |
| 数值比较   | `if(VERSION GREATER 3)`              | 数值比较（也适用于 `EQUAL`, `LESS`, 等） |
| 逻辑组合   | `if(A AND B)` / `if(A OR B)` / `NOT` | 逻辑表达式组合                       |
| 环境变量判断 | `if(DEFINED ENV{MY_ENV})`            | 判断环境变量是否存在                    |
| 文件存在   | `if(EXISTS "path/to/file.txt")`      | 文件是否存在                        |
| 目录判断   | `if(IS_DIRECTORY "path/")`           | 是否是一个目录                       |
| 路径绝对   | `if(IS_ABSOLUTE "path/xxx")`         | 是否是绝对路径                       |
| 目标是否存在 | `if(TARGET MyLib)`                   | CMake 中是否已有该构建目标              |
| 命令是否存在 | `if(COMMAND MyMacro)`                | 是否已定义该命令（function/macro）      |
| 策略是否存在 | `if(POLICY CMP0074)`                 | 检查 CMake 的某个策略是否存在            |
| 正则匹配   | `if(VAR MATCHES "^[0-9]+$")`         | 是否匹配正则表达式                     |
```

## 循环

```te
foreach(var IN LIST item1 item2 item3)
  message(STATUS "Item: ${var}")
endforeach()
```

## CMake 中的“宏（macro）

1. 官方内置的“变量宏”/“内置变量”，这类是 CMake 自带的 常用变量/路径/编译器/平台信息宏，在项目配置中非常常见。

| 变量宏名                             | 说明                               |
| -------------------------------- | -------------------------------- |
| `CMAKE_SOURCE_DIR`               | 顶层 CMakeLists.txt 所在目录           |
| `CMAKE_CURRENT_SOURCE_DIR`       | 当前处理的 CMakeLists.txt 所在目录        |
| `CMAKE_BINARY_DIR`               | 顶层构建目录（通常是 build/）               |
| `CMAKE_CURRENT_BINARY_DIR`       | 当前目录的构建路径                        |
| `CMAKE_PROJECT_NAME`             | `project()` 指定的项目名称              |
| `CMAKE_CXX_COMPILER`             | 使用的 C++ 编译器路径                    |
| `CMAKE_CXX_STANDARD`             | 当前设置的 C++ 标准（如 11, 17）           |
| `CMAKE_SYSTEM_NAME`              | 操作系统名称（如 Linux, Windows, Darwin） |
| `CMAKE_HOST_SYSTEM_NAME`         | 构建机器的系统名（区别于目标系统）                |
| `CMAKE_BUILD_TYPE`               | 构建类型（Debug/Release）              |
| `CMAKE_INSTALL_PREFIX`           | 安装目标路径（默认为 `/usr/local`）         |
| `CMAKE_RUNTIME_OUTPUT_DIRECTORY` | 可执行文件输出目录                        |
| `CMAKE_LIBRARY_OUTPUT_DIRECTORY` | 动态库输出目录                          |
| `CMAKE_ARCHIVE_OUTPUT_DIRECTORY` | 静态库输出目录                          |

2. 自定义宏（macro）命令

CMake 允许你使用 macro() 定义自己的宏函数（类似函数，但不能返回值），功能类似于 function()。

```te
macro(print_var var)
  message(STATUS "${var} = [${${var}}]")
endmacro()

set(NAME "Eamonn")
print_var(NAME)
```

| 特性   | `macro()`             | `function()`      |
| ---- | --------------------- | ----------------- |
| 作用域  | 与调用处 **共享作用域**（变量可修改） | 创建**局部作用域**（变量隔离） |
| 参数传递 | 类似文本替换                | 类似真实函数调用（带作用域）    |
| 使用场景 | 简单重复的指令               | 有副作用/局部变量/递归函数等   |







