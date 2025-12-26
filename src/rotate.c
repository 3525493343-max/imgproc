#include "rotate.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/**
 * 辅助函数：创建旋转后的图像
 * @param img 输入图像
 * @param angle 旋转角度
 * @return 旋转后的图像
 */
Image* rotate_image(const Image* img, int angle) {
    if (!img || !img->data) {
        fprintf(stderr, "错误: 输入图像无效\n");
        return NULL;
    }
    
    // 验证角度
    if (angle != 0 && angle != 90 && angle != 180 && angle != 270) {
        fprintf(stderr, "错误: 不支持的角度 %d，只支持0, 90, 180, 270度\n", angle);
        return NULL;
    }
    
    printf("正在旋转图像，角度: %d度\n", angle);
    
    // 角度为0时直接复制
    if (angle == 0) {
        Image* result = create_image(img->width, img->height, img->channels);
        if (!result) return NULL;
        
        memcpy(result->data, img->data, 
               img->width * img->height * img->channels);
        return result;
    }
    
    // 计算新图像的尺寸
    int new_width, new_height;
    
    if (angle == 90 || angle == 270) {
        // 旋转90度或270度时，宽度和高度互换
        new_width = img->height;
        new_height = img->width;
    } else {
        // 旋转180度时，尺寸不变
        new_width = img->width;
        new_height = img->height;
    }
    
    // 创建输出图像
    Image* result = create_image(new_width, new_height, img->channels);
    if (!result) return NULL;
    
    // 执行旋转操作
    int channels = img->channels;
    
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            // 计算原图像素索引
            int src_idx = (y * img->width + x) * channels;
            
            // 根据角度计算目标位置
            int new_x, new_y;
            
            switch (angle) {
                case 90:
                    // 顺时针旋转90度
                    new_x = img->height - 1 - y;
                    new_y = x;
                    break;
                    
                case 180:
                    // 旋转180度
                    new_x = img->width - 1 - x;
                    new_y = img->height - 1 - y;
                    break;
                    
                case 270:
                    // 顺时针旋转270度（或逆时针90度）
                    new_x = y;
                    new_y = img->width - 1 - x;
                    break;
                    
                default:
                    new_x = x;
                    new_y = y;
                    break;
            }
            
            // 计算目标图像素索引
            int dst_idx = (new_y * new_width + new_x) * channels;
            
            // 复制像素数据
            for (int c = 0; c < channels; c++) {
                result->data[dst_idx + c] = img->data[src_idx + c];
            }
        }
    }
    
    return result;
}