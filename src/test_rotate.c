#include <stdio.h>
#include <stdlib.h>
#include "bmp/bmp.h"
#include "rotate.h"

int main() {
    printf("旋转功能测试\n\n");
    
    // 读取测试图像
    Image* img = read_bmp("test.bmp");
    if (!img) {
        printf("错误: 无法读取 test.bmp\n");
        printf("请确保 test.bmp 文件存在\n");
        return 1;
    }
    
    printf("输入图像信息:\n");
    printf("  宽度: %d 像素\n", img->width);
    printf("  高度: %d 像素\n", img->height);
    printf("  通道数: %d\n\n", img->channels);
    
    // 测试各种角度
    int angles[] = {0, 90, 180, 270};
    char* angle_names[] = {"0度", "90度", "180度", "270度"};
    
    for (int i = 0; i < 4; i++) {
        printf("旋转 %s:\n", angle_names[i]);
        
        Image* rotated = rotate_image(img, angles[i]);
        if (!rotated) {
            printf("  失败!\n");
            continue;
        }
        
        printf("  新尺寸: %dx%d\n", rotated->width, rotated->height);
        
        char filename[100];
        sprintf(filename, "output_rotate_%d.bmp", angles[i]);
        
        if (write_bmp(filename, rotated)) {
            printf("  已保存: %s\n", filename);
        } else {
            printf("  保存失败\n");
        }
        
        free_image(rotated);
        printf("\n");
    }
    
    free_image(img);
    printf("测试完成!\n");
    
    return 0;
}