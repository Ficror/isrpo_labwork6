#include <iostream>
#include <filesystem>
#include "bmp-watermark/bmp-watermark.h"
#include "bmp/bmp.hpp"
#include <fstream>
#include <vector>

void LoadBmp(std::string& path, bmp::bmp& img) {
    std::ifstream in;
    in.open(path);
    while (img.Load(in) != true) {
        std::cout << "Input path to .bmp image to load\n";
        std::cin >> path;
    }
    std::cout << "Image loaded\n";
    in.close();
}

void parser() {
    std::ofstream out;
    std::ifstream mark;
    bmp::bmp img;
    bmp::bmp bmp_mark;
    std::vector<uint8_t> result;
    std::string file_from, file_to, path_to_mark;
    
    std::cout << "Input path to .bmp image to load\n";
    std::cin >> file_from;
    std::cout << "Input path to .bmp image to save\n";
    std::cin >> file_to;
    std::cout << "Input path to .bmp mark\n";
    std::cin >> path_to_mark;

    LoadBmp(file_from, img);
    LoadBmp(path_to_mark, bmp_mark);

    ApplyWaterMark(img, bmp_mark, result);

    out.open(file_to);
    while (img.Save(out) != true) {
        std::cout << "Input path to .bmp image to save\n";
        std::cin >> file_to;
    }
    std::cout << "Image saved\n";
    out.close();
}