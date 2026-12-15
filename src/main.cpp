#include <exception>
#include <filesystem>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>

#include "bmp.hpp"
#include "watermark.hpp"

namespace fs = std::filesystem;

int main(int ac, char** av) {
    if (ac < 4 || (ac - 4) % 2 != 0) {
        std::cerr << "usage: watermark <image> <mark> <output> "
                     "[-x <x>] [-y <y>] [-a <alpha>]\n";
        return 1;
    }

    try {
        std::optional<int> x{};
        std::optional<int> y{};
        std::optional<double> alpha{};

        for (int i = 4; i < ac; i += 2) {
            std::string_view arg = av[i];

            if (arg == "-x") {
                x = std::stoi(av[i + 1]);
            } else if (arg == "-y") {
                y = std::stoi(av[i + 1]);
            } else if (arg == "-a") {
                alpha = std::stod(av[i + 1]);
            } else {
                throw std::invalid_argument("unknown option: " + std::string{arg});
            }
        }

        BmpImage image{fs::path{av[1]}};
        BmpImage mark{fs::path{av[2]}};

        ApplyWatermark(image, mark, x.value_or(image.Width() - mark.Width()),
                       y.value_or(image.Height() - mark.Height()), alpha.value_or(0.5));

        image.Save(fs::path{av[3]});
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';

        return 1;
    }

    return 0;
}
