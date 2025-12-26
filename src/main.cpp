#include "mirror.h"
#include <iostream>

int main(int argc, char* argv[]) {
    if(argc < 3){
        std::cout << "Usage: imgproc -h/-v <input.bmp>\n";
        return 1;
    }

    std::string opt = argv[1];
    std::string path = argv[2];

    Image img = readBMP(path);
    if(img.data.empty()){
        std::cout << "Load failed!\n";
        return 1;
    }

    if(opt == "-h") mirrorH(img);
    else if(opt == "-v") mirrorV(img);
    else {
        std::cout << "Unknown option!\n";
        return 1;
    }

    writeBMP("output.bmp", img);
    std::cout << "Done! Saved to output.bmp\n";
    return 0;
}