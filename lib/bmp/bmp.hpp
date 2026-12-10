#pragma once 

#include <cstdint>
#include <cstddef>
#include <fstream>
#include <vector>

namespace bmp {

const uint16_t kBM = 0x4D42;
const uint32_t kInfoHeaderSize = 40;
const uint32_t kHeaderSize = 14;
const uint16_t kColorPlanesNum = 1;
const uint16_t kColorDepth = 24;



struct BitMapFileHeader {
    uint16_t bfType = kBM;
    uint16_t bfReserved1 = 0;
    uint32_t bfSize;
    uint32_t bfOffsetBits;
    uint16_t bfReserved2 = 0;
};

struct RGBQuad {
    uint8_t rgbBlue;
    uint8_t rgbGreen;
    uint8_t rgbRed;
    uint8_t rgbReserved = 0;
};

struct BitMapInfoHeader {
    uint32_t biSize = kInfoHeaderSize;
    int32_t biWidth = 0; //required to be positive
    int32_t biHeight = 0;
    uint16_t biPlanes = kColorPlanesNum;
    uint16_t biBitCount = kColorDepth;
    int32_t biCompression = 0;
    uint32_t biSizeImage = 0;
    int32_t biXPeldPerMeter = 0;
    int32_t biYPeldPerMeter = 0;
    uint32_t biCrlUsed = 0;
    uint32_t biCrlImportant = 0;
};

class bmp {
public:
    bmp() = default;
    bmp(std::size_t width, std::size_t height);
    /* 
    // This constructor allow you to create a new image
    // with given width & height.
    // Be careful, because pixels array creates also.
    // It is not empty and you dont need to push bach in in 
    */

    bmp& operator=(const bmp& other);


    bool Load(std::ifstream& in);
    bool Save(std::ofstream& out);

    int32_t GetImageHeight() const {
        return bmp_info_.biHeight;
    }
    int32_t GetImageWidth() const {
        return bmp_info_.biWidth;
    }
    std::vector<uint8_t>& GetPixels() {
        return img_pixels_;
    } // all changes in retured vector also applies to class!!!

    bool Apply(std::vector<uint8_t>);
private:
    BitMapInfoHeader bmp_info_;
    std::vector<uint8_t> img_pixels_; // always stores bottom-to-top
};

} // namespace bmp