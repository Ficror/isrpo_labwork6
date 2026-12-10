#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <vector>
#include "bmp/bmp.hpp"
#include "bmp-watermark/bmp-watermark.h"


int RowSize(int width) {
    return ((width * 3 + 3) / 4) * 4;
}

void FillImage(bmp::bmp& image, uint8_t blue, uint8_t green, uint8_t red) {
    uint32_t width = image.GetImageWidth();
    uint32_t height = image.GetImageHeight();
    uint32_t row_size = RowSize(width);

    std::vector<uint8_t> pixels(image.GetPixels().size(), 0);

    for (uint32_t y = 0; y < height; ++y) {
        for (uint32_t x = 0; x < width; ++x) {
            uint32_t index = y * row_size + x * 3;

            pixels[index] = blue;
            pixels[index + 1] = green;
            pixels[index + 2] = red;
        }
    }

    assert(image.Apply(pixels));
}

void CheckPixel(bmp::bmp& image,
                uint32_t x,
                uint32_t y,
                uint8_t blue,
                uint8_t green,
                uint8_t red) {
    uint32_t width = image.GetImageWidth();
    uint32_t height = image.GetImageHeight();
    uint32_t row_size = RowSize(width);

    uint32_t index = (height - 1 - y) * row_size + x * 3;

    const std::vector<uint8_t>& pixels = image.GetPixels();

    assert(pixels[index] == blue);
    assert(pixels[index + 1] == green);
    assert(pixels[index + 2] == red);
}

void TestWatermark() {
    bmp::bmp original(5, 5);
    bmp::bmp mark(2, 2);
    bmp::bmp result(5, 5);

    FillImage(original, 0, 0, 200);
    FillImage(mark, 200, 0, 0);

    bool success = ApplyWaterMark(original, mark, result, 0.5);

    assert(success);

    assert(result.GetImageWidth() == 5);
    assert(result.GetImageHeight() == 5);

    CheckPixel(result, 0, 0, 0, 0, 200);
    CheckPixel(result, 2, 2, 0, 0, 200);
    CheckPixel(result, 4, 2, 0, 0, 200);
    CheckPixel(result, 2, 4, 0, 0, 200);

    CheckPixel(result, 3, 3, 100, 0, 100);
    CheckPixel(result, 4, 3, 100, 0, 100);
    CheckPixel(result, 3, 4, 100, 0, 100);
    CheckPixel(result, 4, 4, 100, 0, 100);

    CheckPixel(original, 4, 4, 0, 0, 200);
}

// Тест 2: коэффициент равен нулю.
void TestZeroCoefficient() {
    bmp::bmp original(5, 5);
    bmp::bmp mark(2, 2);
    bmp::bmp result(5, 5);

    FillImage(original, 0, 0, 200);
    FillImage(mark, 200, 0, 0);

    bool success = ApplyWaterMark(original, mark, result, 0.0);

    assert(success);

    CheckPixel(result, 4, 4, 0, 0, 200);
}

// Тест 3: коэффициент равен единице.
void TestFullCoefficient() {
    bmp::bmp original(5, 5);
    bmp::bmp mark(2, 2);
    bmp::bmp result(5, 5);

    FillImage(original, 0, 0, 200);
    FillImage(mark, 200, 0, 0);

    bool success = ApplyWaterMark(original, mark, result, 1.0);

    assert(success);

    CheckPixel(result, 4, 4, 200, 0, 0);
}

// Тест 4: водяной знак больше оригинала.
void TestOversizedWatermark() {
    bmp::bmp original(5, 5);
    bmp::bmp mark(6, 6);
    bmp::bmp result(5, 5);

    bool success = ApplyWaterMark(original, mark, result, 0.5);

    assert(!success);
}

// Тест 5: неправильный коэффициент.
void TestInvalidCoefficient() {
    bmp::bmp original(5, 5);
    bmp::bmp mark(2, 2);
    bmp::bmp result(5, 5);
    assert(!ApplyWaterMark(original, mark, result, -0.5));
    assert(!ApplyWaterMark(original, mark, result, 1.5));
}

int main() {
    TestWatermark();
    TestZeroCoefficient();
    TestFullCoefficient();
    TestOversizedWatermark();
    TestInvalidCoefficient();

    std::cout << "All watermark tests passed!\n";

    return 0;
}