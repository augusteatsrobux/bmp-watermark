#ifndef WATERMARK_HPP
#define WATERMARK_HPP

#include "bmp.hpp"

void ApplyWatermark(BmpImage& image, const BmpImage& watermark, int x, int y, double alpha = 0.5);

#endif  // WATERMARK_HPP
