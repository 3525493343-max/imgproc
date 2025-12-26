#ifndef ROTATE_H
#define ROTATE_H

#include "image.h"

/**
 * 旋转图像
 * @param img 输入图像指针
 * @param angle 旋转角度（0, 90, 180, 270）
 * @return 旋转后的图像指针，失败返回NULL
 */
Image* rotate_image(const Image* img, int angle);

#endif