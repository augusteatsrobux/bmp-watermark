#include "../include/watermark.hpp"

#include <cassert>
#include <stdexcept>

int main() {
    BmpImage image("tests/data/base.bmp");
    BmpImage watermark("tests/data/watermark.bmp");
    BmpImage expected("tests/data/expected.bmp");

    ApplyWatermark(image, watermark, 1, 2);  // alpha = 0.5 из watermark.hpp

    assert(image.Width() == expected.Width());
    assert(image.Height() == expected.Height());

    for (int y = 0; y < image.Height(); ++y) {
        for (int x = 0; x < image.Width(); ++x) {
            const Pixel& actual = image.At(x, y);
            const Pixel& wanted = expected.At(x, y);
            assert(actual.b == wanted.b);
            assert(actual.g == wanted.g);
            assert(actual.r == wanted.r);
        }
    }

    // Ширина картинки 4, ширина знака 2. При x = 3 знак выходит за край.
    bool caught = false;
    try {
        ApplyWatermark(image, watermark, 3, 2);
    } catch (const std::invalid_argument&) {
        caught = true;
    }
    assert(caught);
}