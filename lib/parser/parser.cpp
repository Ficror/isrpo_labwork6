#include <iostream>
#include <filesystem>
#include "bmp-watermark/bmp-watermark.h"
#include "bmp/bmp.hpp"
#include <fstream>
#include <vector>

bool LoadBmp(std::string& path, bmp::bmp& img) {
    std::ifstream in;
    while (true) {
        in.open(path, std::ios::binary);
        if (img.Load(in)) {
            std::cout << "Image loaded\n";
            in.close();
            return true;
        }
        in.close();
        in.clear();
        std::cout << "Input path to .bmp image to load\n";
        if (!(std::cin >> path)) {
            return false;
        }
    }
}

void parser() {
    std::ofstream out;
    std::ifstream mark;
    bmp::bmp img;
    bmp::bmp bmp_mark;
    std::string file_from, file_to, path_to_mark;
    
    std::cout << "Input path to .bmp image to load\n";
    if (!(std::cin >> file_from)) { 
        return;
    }

    std::cout << "Input path to .bmp image to save\n";
    if (!(std::cin >> file_to)) {
        return;
    }

    std::cout << "Input path to .bmp mark\n";
    if (!(std::cin >> path_to_mark)) {
        return;
    }

    if (!LoadBmp(file_from, img) || !LoadBmp(path_to_mark, bmp_mark)) {
        return;
    }

    bmp::bmp result(img.GetImageWidth(), img.GetImageHeight());
    if (!ApplyWaterMark(img, bmp_mark, result)) return;

    while (true) {
        out.open(file_to, std::ios::binary);
        if (result.Save(out) && out) {
            out.close();
            if (out) break;
        }
        out.close();
        out.clear();
        std::cout << "Input path to .bmp image to save\n";
        if (!(std::cin >> file_to)) {
            return;
        }
    }
    std::cout << "Image saved\n";
}
