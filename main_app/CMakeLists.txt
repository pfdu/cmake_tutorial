# main_app的CMakeLists.txt
# 设置最低CMake版本要求
cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(main_app)

# 设置C标准
set(CMAKE_C_STANDARD 99)

# 创建可执行文件
add_executable(main_app main.c)

# 链接math_lib静态库
# 注意：这里假设math_lib已经被构建
target_link_libraries(main_app math_lib)

# 包含math_lib的头文件目录
target_include_directories(main_app PRIVATE ../math_lib/include)