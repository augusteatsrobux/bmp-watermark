#include "bmp.hpp"
#include <fstream>
#include <stdexcept>

BmpImage::BmpImage(const std::filesystem::path& path) { Load(path); }

BmpImage::BmpImage(int width, int height)
    : width_(width), height_(height), frame_(width * height) {
    if (width <= 0 || height <= 0)
        throw std::invalid_argument("Invalid dimensions");
}

void BmpImage::Load(const std::filesystem::path& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) throw std::runtime_error("Cannot open: " + path.string());

    uint16_t magic; f.read((char*)&magic, 2);
    if (magic != 0x4D42) throw std::runtime_error("Not a BMP");

    f.seekg(10); uint32_t offset, hdr_sz;
    f.read((char*)&offset, 4);

    f.seekg(18); int32_t w, h;
    f.read((char*)&w, 4); f.read((char*)&h, 4);
    if (w <= 0 || h == 0) throw std::runtime_error("Bad dimensions");

    f.seekg(28); uint16_t bpp; f.read((char*)&bpp, 2);
    if (bpp != 24) throw std::runtime_error("Not 24-bit");

    f.seekg(30); uint32_t comp; f.read((char*)&comp, 4);
    if (comp != 0) throw std::runtime_error("Compressed");

    cppf.seekg(offset);
    width_ = w; height_ = (h < 0) ? -h : h;
    bool top_down = (h < 0);
    frame_.resize(width_ * height_);

    int pad = ((width_ * 3 + 3) / 4) * 4 - width_ * 3;
    for (int y = 0; y < height_; ++y) {
        int my = top_down ? y : (height_ - 1 - y);
        for (int x = 0; x < width_; ++x) {
            f.read((char*)&frame_[my * width_ + x], 3);
            if (!f) throw std::runtime_error("Read error");
        }
        if (pad) f.seekg(pad, std::ios::cur);
    }
}

void BmpImage::Save(const std::filesystem::path& path) const {
    if (width_ <= 0 || height_ <= 0)
        throw std::runtime_error("Empty image");

    std::ofstream f(path, std::ios::binary);
    if (!f) throw std::runtime_error("Cannot create: " + path.string());

    int pad = ((width_ * 3 + 3) / 4) * 4 - width_ * 3;
    uint32_t img_sz = ((width_ * 3 + 3) / 4) * 4 * height_;
    uint32_t file_sz = 54 + img_sz;

    //heading
    uint16_t magic = 0x4D42, res = 0;
    uint32_t offset = 54;
    f.write((char*)&magic, 2);
    f.write((char*)&file_sz, 4);
    f.write((char*)&res, 2); f.write((char*)&res, 2);
    f.write((char*)&offset, 4);

    uint32_t hdr_sz = 40, comp = 0, ppm = 2835, colors = 0;
    uint16_t planes = 1, bpp = 24;
    f.write((char*)&hdr_sz, 4);
    f.write((char*)&width_, 4);
    f.write((char*)&height_, 4);
    f.write((char*)&planes, 2);
    f.write((char*)&bpp, 2);
    f.write((char*)&comp, 4);
    f.write((char*)&img_sz, 4);
    f.write((char*)&ppm, 4); f.write((char*)&ppm, 4);
    f.write((char*)&colors, 4); f.write((char*)&colors, 4);

    // Pixels
    for (int y = 0; y < height_; ++y) {
        int fy = height_ - 1 - y;
        for (int x = 0; x < width_; ++x)
            f.write((char*)&frame_[fy * width_ + x], 3);
        if (pad) { char z[3] = {}; f.write(z, pad); }
    }
    if (!f) throw std::runtime_error("Write error");
}

int BmpImage::Width() const { return width_; }
int BmpImage::Height() const { return height_; }

Pixel& BmpImage::At(int x, int y) {
    if (x < 0 || x >= width_ || y < 0 || y >= height_)
        throw std::out_of_range("Out of bounds");
    return frame_[y * width_ + x];
}

const Pixel& BmpImage::At(int x, int y) const {
    if (x < 0 || x >= width_ || y < 0 || y >= height_)
        throw std::out_of_range("Out of bounds");
    return frame_[y * width_ + x];
}