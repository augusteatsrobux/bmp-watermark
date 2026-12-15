#include "../include/watermark.hpp"

#include <cmath>
#include <stdexcept>

namespace {

std::uint8_t BlendChannel(std::uint8_t background, std::uint8_t watermark, double alpha) {
    double result = (1.0 - alpha) * background + alpha * watermark;
    return static_cast<std::uint8_t>(std::lround(result));
}

}  // namespace

void ApplyWatermark(BmpImage& image, const BmpImage& watermark, int x, int y, double alpha) {
    if (!std::isfinite(alpha) || alpha < 0.0 || alpha > 1.0) {
        throw std::invalid_argument("Alpha must be between 0 and 1");
    }

    if (image.Width() <= 0 || image.Height() <= 0 || watermark.Width() <= 0 || watermark.Height() <= 0) {
        throw std::invalid_argument("Image dimensions must be positive");
    }

    if (x < 0 || y < 0 || x > image.Width() - watermark.Width() || y > image.Height() - watermark.Height()) {
        throw std::invalid_argument("Watermark does not fit inside the image");
    }

    for (int row = 0; row < watermark.Height(); ++row) {
        for (int col = 0; col < watermark.Width(); ++col) {
            const Pixel& src = watermark.At(col, row);
            Pixel& dst = image.At(x + col, y + row);

            dst.b = BlendChannel(dst.b, src.b, alpha);
            dst.g = BlendChannel(dst.g, src.g, alpha);
            dst.r = BlendChannel(dst.r, src.r, alpha);
        }
    }
}