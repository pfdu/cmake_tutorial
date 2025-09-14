# CMake完整教程：从入门到实践

## 目录
1. [CMake基础概念](#cmake基础概念)
2. [项目结构说明](#项目结构说明)
3. [CMakeLists.txt详解](#cmakeliststxt详解)
4. [编译和运行](#编译和运行)
5. [CMake技巧和心得](#cmake技巧和心得)
6. [常见问题解决](#常见问题解决)

## CMake基础概念

### 什么是CMake？
CMake是一个跨平台的构建系统生成器。它不直接构建项目，而是生成本地构建系统的文件（如Makefile、Visual Studio项目文件等）。

### 核心概念
- **Target（目标）**: 可执行文件、库文件等
- **Library（库）**: 静态库(.a)或动态库(.so/.dll)
- **Subdirectory（子目录）**: 包含独立CMakeLists.txt的目录
- **Variable（变量）**: 存储路径、选项等信息

## 项目结构说明

我们的示例项目结构如下：
```
cmake_learn/
├── CMakeLists.txt          # 根目录构建文件
├── math_lib/               # 数学库组件
│   ├── CMakeLists.txt      # 库的构建文件
│   ├── include/
│   │   └── math_utils.h    # 库的头文件
│   └── src/
│       └── math_utils.c    # 库的源文件
└── main_app/               # 主程序组件
    ├── CMakeLists.txt      # 主程序构建文件
    └── main.c              # 主程序源文件
```

### 设计思路
1. **分离关注点**: 库和主程序分别管理
2. **先库后程序**: 确保依赖关系正确
3. **模块化**: 每个组件都有独立的CMakeLists.txt

## CMakeLists.txt详解

### 1. 根目录CMakeLists.txt
```cmake
# 设置最低版本要求
cmake_minimum_required(VERSION 3.10)

# 项目信息
project(cmake_learn_project VERSION 1.0.0)

# 设置C标准
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# 设置输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 添加子目录（顺序很重要！）
add_subdirectory(math_lib)  # 先构建库
add_subdirectory(main_app)  # 再构建主程序
```

**关键点说明：**
- `cmake_minimum_required`: 确保CMake版本兼容性
- `project()`: 定义项目名称和版本
- `set()`: 设置变量值
- `add_subdirectory()`: 包含子目录，顺序很重要

### 2. 库的CMakeLists.txt (math_lib/CMakeLists.txt)
```cmake
# 库项目设置
project(math_lib)

# 包含头文件目录
include_directories(include)

# 收集源文件
file(GLOB SOURCES "src/*.c")

# 创建静态库
add_library(math_lib STATIC ${SOURCES})

# 设置公共头文件目录
target_include_directories(math_lib PUBLIC include)
```

**关键点说明：**
- `add_library(name STATIC sources)`: 创建静态库
- `target_include_directories(target PUBLIC dir)`: 设置公共头文件目录
- `file(GLOB)`: 自动收集文件（适合小项目）

### 3. 主程序CMakeLists.txt (main_app/CMakeLists.txt)
```cmake
# 主程序项目设置
project(main_app)

# 创建可执行文件
add_executable(main_app main.c)

# 链接库
target_link_libraries(main_app math_lib)

# 包含头文件（如果需要）
target_include_directories(main_app PRIVATE ../math_lib/include)
```

**关键点说明：**
- `add_executable(name sources)`: 创建可执行文件
- `target_link_libraries(target libs)`: 链接库文件
- `PRIVATE`: 仅当前目标使用，不传播给依赖者

## 编译和运行

### 标准构建流程
```bash
# 1. 创建构建目录
mkdir build
cd build

# 2. 生成构建文件
cmake ..

# 3. 编译项目
make
# 或者使用: cmake --build .

# 4. 运行程序
./bin/main_app
```

### 不同构建类型
```bash
# Debug版本（默认）
cmake -DCMAKE_BUILD_TYPE=Debug ..

# Release版本
cmake -DCMAKE_BUILD_TYPE=Release ..
```

## CMake技巧和心得

### 1. 目录结构最佳实践
- **源码外构建**: 始终在单独的build目录中构建
- **模块化设计**: 每个库/组件都有独立的CMakeLists.txt
- **清晰的目录结构**: include、src、test分离

### 2. 变量使用技巧
```cmake
# 使用变量提高可维护性
set(PROJECT_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(PROJECT_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)

# 条件编译
if(WIN32)
    # Windows特定设置
elseif(UNIX)
    # Unix/Linux特定设置
endif()
```

### 3. 依赖管理
```cmake
# 查找系统库
find_package(PkgConfig REQUIRED)

# 设置依赖关系
add_dependencies(main_app math_lib)
```

### 4. 编译选项管理
```cmake
# 添加编译选项
target_compile_options(math_lib PRIVATE -Wall -Wextra)

# 添加预处理器定义
target_compile_definitions(math_lib PRIVATE DEBUG_MODE=1)
```

### 5. 安装配置
```cmake
# 安装可执行文件
install(TARGETS main_app DESTINATION bin)

# 安装库文件
install(TARGETS math_lib DESTINATION lib)

# 安装头文件
install(FILES math_lib/include/math_utils.h DESTINATION include)
```

## 常见问题解决

### 1. 头文件找不到
**问题**: `fatal error: 'xxx.h' file not found`

**解决方案**:
```cmake
# 方法1: 使用target_include_directories
target_include_directories(target PRIVATE path/to/headers)

# 方法2: 使用include_directories（全局）
include_directories(path/to/headers)
```

### 2. 库链接失败
**问题**: `undefined reference to 'function_name'`

**解决方案**:
```cmake
# 确保库已构建并正确链接
target_link_libraries(main_app math_lib)

# 检查add_subdirectory的顺序
add_subdirectory(math_lib)  # 先构建库
add_subdirectory(main_app)  # 后构建主程序
```

### 3. 构建目录混乱
**问题**: 源码目录被构建文件污染

**解决方案**:
```bash
# 始终使用源码外构建
mkdir build && cd build
cmake ..

# 清理时只需删除build目录
rm -rf build
```

### 4. 跨平台兼容性
```cmake
# 处理不同平台的差异
if(WIN32)
    set(PLATFORM_LIBS ws2_32)
elseif(UNIX)
    set(PLATFORM_LIBS pthread)
endif()

target_link_libraries(main_app ${PLATFORM_LIBS})
```

## 进阶技巧

### 1. 使用生成器表达式
```cmake
# 根据构建类型设置不同的编译选项
target_compile_options(math_lib PRIVATE
    $<$<CONFIG:Debug>:-g -O0>
    $<$<CONFIG:Release>:-O3>
)
```

### 2. 自定义函数
```cmake
# 定义可重用的函数
function(add_my_library name)
    add_library(${name} STATIC ${ARGN})
    target_include_directories(${name} PUBLIC include)
endfunction()

# 使用自定义函数
add_my_library(math_lib src/math_utils.c)
```

### 3. 配置文件生成
```cmake
# 生成配置头文件
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/config.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/config.h
)
```

## 总结

CMake的核心思想是：
1. **声明式**: 描述你想要什么，而不是如何做
2. **目标导向**: 一切围绕target（可执行文件、库）展开
3. **依赖管理**: 明确依赖关系，确保构建顺序
4. **跨平台**: 一套配置，多平台构建

掌握这些概念和技巧，你就能高效地使用CMake管理复杂的C/C++项目了！
