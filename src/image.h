#ifndef IMAGE_H
#define IMAGE_H

typedef struct {
    int width;
    int height;
    int channels;
    unsigned char* data;
} Image;

// 创建和释放图像的函数
Image* create_image(int width, int height, int channels);
void free_image(Image* img);

#endif