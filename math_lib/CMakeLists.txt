# math_lib库的CMakeLists.txt
# 设置最低CMake版本要求
cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(math_lib)

# 设置C标准
set(CMAKE_C_STANDARD 99)

# 添加头文件目录
include_directories(include)

# 收集所有源文件
file(GLOB SOURCES "src/*.c")

# 创建静态库
add_library(math_lib STATIC ${SOURCES})

# 设置库的输出目录（可选）
set_target_properties(math_lib PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
)

# 为库设置包含目录，这样链接此库的目标可以找到头文件
target_include_directories(math_lib PUBLIC include)