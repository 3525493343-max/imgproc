#include <stdio.h>
#include "bmp/bmp.h"

int main() {
    printf("Image Processing Project\n");
    
    // 测试 BMP 模块
    Image* img = read_bmp("test.bmp");
    if (img) {
        printf("Loaded BMP: %dx%d (channels: %d)\n", 
               img->width, img->height, img->channels);
        
        if (write_bmp("output.bmp", img)) {
            printf("Saved as output.bmp\n");
        }
        
        free_image(img);
    } else {
        printf("Failed to load test.bmp (make sure the file exists)\n");
    }
    
    return 0;
}