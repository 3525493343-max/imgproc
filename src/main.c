#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bmp/bmp.h"
#include "rotate.h"

// 旋转功能单独的函数
void handle_rotation(int argc, char* argv[]) {
    if (argc != 5) {
        printf("错误: 旋转模式需要4个参数\n");
        printf("用法: %s -r input.bmp angle output.bmp\n", argv[0]);
        printf("angle: 0, 90, 180, 270度\n");
        return;
    }
    
    char* input_file = argv[2];
    int angle = atoi(argv[3]);
    char* output_file = argv[4];
    
    // 验证角度
    if (angle != 0 && angle != 90 && angle != 180 && angle != 270) {
        printf("错误: 不支持的角度 %d，只支持0, 90, 180, 270度\n", angle);
        return;
    }
    
    printf("正在旋转图像: %s -> %s (角度: %d°)\n", input_file, output_file, angle);
    
    // 读取输入图像
    Image* img = read_bmp(input_file);
    if (!img) {
        printf("错误: 无法读取文件 %s\n", input_file);
        return;
    }
    
    printf("输入图像: %dx%d, %d通道\n", img->width, img->height, img->channels);
    
    // 旋转图像
    Image* rotated = rotate_image(img, angle);
    if (!rotated) {
        printf("错误: 旋转失败\n");
        free_image(img);
        return;
    }
    
    // 保存结果
    if (write_bmp(output_file, rotated)) {
        printf("成功: 已保存为 %s (%dx%d)\n", output_file, 
               rotated->width, rotated->height);
    } else {
        printf("错误: 保存失败\n");
    }
    
    // 清理内存
    free_image(img);
    free_image(rotated);
}

// 显示帮助信息
void print_help(char* program_name) {
    printf("图像处理程序 - imgproc\n\n");
    printf("当前支持功能:\n");
    printf("  1. 基本功能:\n");
    printf("    %s test.bmp output.bmp\n", program_name);
    printf("    说明: 读取并保存BMP图像\n\n");
    
    printf("  2. 旋转图像:\n");
    printf("    %s -r input.bmp angle output.bmp\n", program_name);
    printf("    参数:\n");
    printf("      -r : 执行旋转操作\n");
    printf("      angle: 旋转角度 (0, 90, 180, 270)\n");
    printf("    示例: %s -r test.bmp 90 output.bmp\n\n", program_name);
    
    printf("  3. 帮助:\n");
    printf("    %s -h 或 %s --help\n", program_name, program_name);
}

int main(int argc, char* argv[]) {
    // 如果没有参数，显示基本用法
    if (argc == 1) {
        printf("图像处理程序 - imgproc\n");
        printf("用法: %s [选项] <输入文件> [参数] <输出文件>\n", argv[0]);
        printf("使用 %s -h 查看详细帮助\n", argv[0]);
        return 0;
    }
    
    // 帮助信息
    if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0) {
        print_help(argv[0]);
        return 0;
    }
    
    // 旋转模式
    if (strcmp(argv[1], "-r") == 0) {
        handle_rotation(argc, argv);
        return 0;
    }
    
    // 原始功能：直接复制BMP（保持向后兼容）
    if (argc == 3) {
        printf("复制BMP图像: %s -> %s\n", argv[1], argv[2]);
        
        Image* img = read_bmp(argv[1]);
        if (!img) {
            printf("错误: 无法读取文件 %s\n", argv[1]);
            return 1;
        }
        
        printf("图像信息: %dx%d, %d通道\n", 
               img->width, img->height, img->channels);
        
        if (write_bmp(argv[2], img)) {
            printf("成功: 已保存为 %s\n", argv[2]);
        } else {
            printf("错误: 保存失败\n");
        }
        
        free_image(img);
        return 0;
    }
    
    // 参数错误
    printf("错误: 无效的参数\n");
    printf("用法: %s [选项] <输入文件> [参数] <输出文件>\n", argv[0]);
    printf("使用 %s -h 查看详细帮助\n", argv[0]);
    
    return 1;
}