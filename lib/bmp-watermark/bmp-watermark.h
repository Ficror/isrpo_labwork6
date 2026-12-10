#pragma once
#include <cstdint>
#include <vector>

bool ApplyWaterMark(bmp::bmp& original, bmp::bmp& mark, std::vector<uint8_t>& result, double k = 0.3);