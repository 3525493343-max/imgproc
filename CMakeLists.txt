cmake_minimum_required(VERSION 3.10)
project(imgproc)

# 设置 C 标准
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# 添加可执行文件
add_executable(imgproc src/main.c)

# 包含头文件目录
target_include_directories(imgproc PRIVATE src)

# 添加子目录（包含 bmp 模块）
add_subdirectory(src/bmp)

# 链接 bmp 库
target_link_libraries(imgproc bmp)