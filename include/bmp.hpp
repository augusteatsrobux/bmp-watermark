#ifndef BMP_HPP
#define BMP_HPP

#include <cstdint>
#include <filesystem>
#include <vector>

struct Pixel {
    std::uint8_t b{};
    std::uint8_t g{};
    std::uint8_t r{};
};

class BmpImage {
    int width_{};
    int height_{};
    std::vector<Pixel> frame_;

  public:
    explicit BmpImage(const std::filesystem::path& path);
    BmpImage(int width, int height);

    void Load(const std::filesystem::path& path);
    void Save(const std::filesystem::path& path) const;

    int Width() const;
    int Height() const;

    Pixel& At(int x, int y);
    const Pixel& At(int x, int y) const;
};

#endif  // BMP_HPP
