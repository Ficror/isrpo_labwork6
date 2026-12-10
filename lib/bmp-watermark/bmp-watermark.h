#pragma once
#include <cstdint>
#include <vector>
#include "bmp/bmp.hpp"

bool ApplyWaterMark(bmp::bmp& original, bmp::bmp& mark, bmp::bmp& result, double k = 0.3);