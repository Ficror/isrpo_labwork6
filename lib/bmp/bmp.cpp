#include <iostream>
#include <cstddef>
#include <fstream>
#include <cassert>
#include <cstdint>
#include <algorithm>

#include "bmp.hpp"

using pixel_it = std::vector<uint8_t>::iterator; 
namespace {

    bool IsBmp(std::ifstream& in) {
        uint16_t tmp{};
        in.read((char*)&tmp, 2);
        return tmp == bmp::kBM;

    }

    uint32_t GetRowSize(uint16_t bits_per_pixel, int32_t img_width) {
        return ((bits_per_pixel * img_width + 31) / 32) * 4;
    }

} // namespace

namespace bmp {

    bool bmp::Load(std::ifstream& in) {
        if (!in.is_open()) {
            std::cerr << "File didn`t open\n";
            return false;
        }
        if (in.peek() == std::ifstream::traits_type::eof()) {
            std::cerr << "Input file is empty\n";
            return false;
        }

        BitMapFileHeader bit_map_file_header;
        in.read(reinterpret_cast<char*>(&bit_map_file_header.bfType), sizeof(uint16_t));
        in.read(reinterpret_cast<char*>(&bit_map_file_header.bfSize), sizeof(uint32_t));
        in.read(reinterpret_cast<char*>(&bit_map_file_header.bfReserved1), sizeof(uint16_t));
        in.read(reinterpret_cast<char*>(&bit_map_file_header.bfReserved2), sizeof(uint16_t));
        in.read(reinterpret_cast<char*>(&bit_map_file_header.bfOffsetBits), sizeof(uint32_t));


        if (bit_map_file_header.bfType != kBM) {
            std::cerr << "Wrong file type!\n";
            return false;
        }
        if (bit_map_file_header.bfReserved1 != 0 || bit_map_file_header.bfReserved2 != 0) {
            std::cerr << "File damaged: reserved space isn't empty!\n";
            return false;
        }

        in.read(reinterpret_cast<char*>(&bmp_info_), sizeof(BitMapInfoHeader));
        if (bmp_info_.biSize != kInfoHeaderSize) {
            std::cerr << "File damaged: wrong header size!\n";
            return false;
        }
        if (bmp_info_.biPlanes != kColorPlanesNum) {
            std::cerr << "File damaged: wrong color planes num!\n";
            return false;
        }
        if (bmp_info_.biBitCount != kColorDepth) {
            std::cerr << "File damaged: wrong color depth!\n";
            return false;
        }
        if (bmp_info_.biWidth < 0) {
            std::cerr << "File damaged: wrong width!\n";
            return false;
        }

        if (bmp_info_.biHeight < 0) {
            std::vector<uint8_t> tmp(bmp_info_.biSizeImage);
            img_pixels_ = std::vector<uint8_t>(bmp_info_.biSizeImage);

            in.read(reinterpret_cast<char*>(tmp.data()), bmp_info_.biSizeImage);    
            uint32_t row_size = GetRowSize(kColorDepth, bmp_info_.biWidth);
            pixel_it tmp_cur = tmp.begin();
            pixel_it img_cur = img_pixels_.end() - 1 - row_size;
            while (tmp_cur != tmp.end()) {
                std::copy(tmp_cur, tmp_cur + row_size, img_cur);
                img_cur -= row_size;
                tmp_cur += row_size;
            }

        } else {
            img_pixels_ = std::vector<uint8_t>(bmp_info_.biSizeImage);
            in.read(reinterpret_cast<char*>(img_pixels_.data()), bmp_info_.biSizeImage);
        }
        return true;
    }

    bool bmp::Save(std::ofstream& out) {
        if (!out.is_open()) {
            return false;
        }
        BitMapFileHeader bit_map_file_header = {
            .bfSize = static_cast<uint32_t>(kInfoHeaderSize + kHeaderSize + img_pixels_.size()),
            .bfOffsetBits = kInfoHeaderSize + kHeaderSize,
        };
        
        out.write(reinterpret_cast<char*>(&bit_map_file_header.bfType), sizeof(uint16_t));
        out.write(reinterpret_cast<char*>(&bit_map_file_header.bfSize), sizeof(uint32_t));
        out.write(reinterpret_cast<char*>(&bit_map_file_header.bfReserved1), sizeof(uint16_t));
        out.write(reinterpret_cast<char*>(&bit_map_file_header.bfReserved2), sizeof(uint16_t));
        out.write(reinterpret_cast<char*>(&bit_map_file_header.bfOffsetBits), sizeof(uint32_t));
        out.write(reinterpret_cast<char*>(&bmp_info_), sizeof(BitMapInfoHeader));

        if (bmp_info_.biHeight < 0) {
            std::vector<uint8_t> tmp(img_pixels_.size());

            uint32_t row_size = GetRowSize(kColorDepth, bmp_info_.biWidth);
            pixel_it tmp_cur = tmp.begin();
            pixel_it img_cur = img_pixels_.end() - 1 - row_size;
            while (tmp_cur != tmp.end()) {
                std::copy(img_cur, img_cur + row_size, tmp_cur);
                img_cur -= row_size;
                tmp_cur += row_size;
            }
            out.write(reinterpret_cast<char*>(tmp.data()), tmp.size());

        } else {
            out.write(reinterpret_cast<char*>(img_pixels_.data()), img_pixels_.size());
        }
        return true;
    }

    bmp::bmp(std::size_t width, std::size_t height) : bmp_info_{.biWidth = static_cast<int32_t>(width) ,
                                                                .biHeight = static_cast<int32_t>(height) , 
                                                                .biSizeImage = static_cast<uint32_t>(height * GetRowSize(kColorDepth, width))}
                                                    , img_pixels_(bmp_info_.biSizeImage) {

    }

    bmp& bmp::operator=(const bmp& other) {
        if (this == &other) {
            return *this;
        }
        bmp_info_ = other.bmp_info_;
        img_pixels_ = other.img_pixels_;
        return *this;
    }

    bool bmp::Apply(std::vector<uint8_t> other_pixels) {
        if (other_pixels.size() != bmp_info_.biSizeImage) {
            std::cerr << "Invalid image size!\n";
            return false;
        }
        img_pixels_ = other_pixels;
        return true;
    }


} // namespace bmp