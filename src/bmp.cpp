#include <fstream>
#include <vector>
#include <cstdint>
#include <string>

struct pixel {
    uint8_t b, g, r;
};

class bmp {
    int width, height;
    std::vector<pixel> frame;
public:
    bmp(const std::string& filename) {
        std::ifstream file(filename, std::ios::binary);
        file.seekg(18);
        file.read(reinterpret_cast<char*>(&width), 4);
        file.read(reinterpret_cast<char*>(&height), 4);
        
        file.seekg(54);
        int row_size = (width * 3 + 3) & ~3;
        frame.resize(width * height);
        
        for (int y = 0; y < height; y++) {
            file.read(reinterpret_cast<char*>(&frame[y * width]), width * 3);
            file.seekg(row_size - width * 3, std::ios::cur);
        }
    }
    
    void save(const std::string& filename) {
        std::ofstream file(filename, std::ios::binary);
    }
};