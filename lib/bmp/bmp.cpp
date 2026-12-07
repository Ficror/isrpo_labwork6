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
            return false;
        }
        if (in.peek() == std::ifstream::traits_type::eof()) {
            return false;
        }

        BitMapFileHeader bit_map_file_header;
        in.read(reinterpret_cast<char*>(&bit_map_file_header), sizeof(BitMapFileHeader));
        if (bit_map_file_header.bfType != kBM) {
            std::cerr << "Wrong file type!\n";
            return false;
        }
        if (bit_map_file_header.bfReserved1 != 0 || bit_map_file_header.bfReserved2 != 0) {
            std::cerr << "File damaged: reserved space isn't empty!\n";
            return false;
        }

        BitMapInfoHeader bit_map_info_header;
        in.read(reinterpret_cast<char*>(&bit_map_info_header), sizeof(BitMapInfoHeader));
        if (bit_map_info_header.biSize != kInfoHeaderSize) {
            std::cerr << "File damaged: wrong header size!\n";
            return false;
        }
        if (bit_map_info_header.biPlanes != kColorPlanesNum) {
            std::cerr << "File damaged: wrong color planes num!\n";
            return false;
        }
        if (bit_map_info_header.biBitCount != kColorDepth) {
            std::cerr << "File damaged: wrong color depth!\n";
            return false;
        }
        if (bit_map_info_header.biWidth < 0) {
            std::cerr << "File damaged: wrong width!\n";
            return false;
        }

        img_width_ = bit_map_info_header.biWidth;
        img_height_ = bit_map_info_header.biHeight;

        if (img_height_ < 0) {
            std::vector<uint8_t> tmp(bit_map_info_header.biSizeImage);
            img_pixels_ = std::vector<uint8_t>(bit_map_info_header.biSizeImage);

            in.read(reinterpret_cast<char*>(tmp.data()), bit_map_info_header.biSizeImage);    
            uint32_t row_size = GetRowSize(kColorDepth, img_width_);
            pixel_it tmp_cur = tmp.begin();
            pixel_it img_cur = img_pixels_.end() - 1 - row_size;
            while (tmp_cur != tmp.end()) {
                std::copy(tmp_cur, tmp_cur + row_size, img_cur);
                img_cur -= row_size;
                tmp_cur += row_size;
            }

        } else {
            img_pixels_ = std::vector<uint8_t>(bit_map_info_header.biSizeImage);
            in.read(reinterpret_cast<char*>(img_pixels_.data()), bit_map_info_header.biSizeImage);
        }
        return true;
    }

    bool bmp::Save(std::ofstream& out) {
        if (!out.is_open()) {
            return false;
        }
        BitMapFileHeader bit_map_file_header = {
            .bfSize = kInfoHeaderSize + kHeaderSize + img_pixels_.size(),
            .bfOffsetBits = kInfoHeaderSize + kHeaderSize,
        };
        BitMapInfoHeader bit_map_info_header = {
            .biWidth = img_width_,
            .biHeight = img_height_,
            .biSizeImage = img_pixels_.size(),
        };
        
        out.write(reinterpret_cast<char*>(&bit_map_file_header), sizeof(BitMapFileHeader));
        out.write(reinterpret_cast<char*>(&bit_map_info_header), sizeof(BitMapInfoHeader));

        if (img_height_ < 0) {
            std::vector<uint8_t> tmp(img_pixels_.size());

            uint32_t row_size = GetRowSize(kColorDepth, img_width_);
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
}