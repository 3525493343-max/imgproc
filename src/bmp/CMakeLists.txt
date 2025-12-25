# 创建 bmp 静态库
add_library(bmp STATIC bmp.c)
# 包含上级目录以找到 image.h
target_include_directories(bmp PUBLIC ../)