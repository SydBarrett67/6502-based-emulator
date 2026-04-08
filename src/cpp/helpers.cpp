#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <termios.h>
#include <unistd.h>

std::vector<uint8_t> loadFromFile(const std::string& path) {
    std::ifstream f(path, std::ios::binary | std::ios::ate);
    if (!f) {
        std::cerr << "Failed to open file: " << path << "\n";
        return {};
    }

    // get file size
    std::streamsize size = f.tellg();
    f.seekg(0, std::ios::beg);

    std::vector<uint8_t> data(size);
    if (!f.read((char*)data.data(), size)) {
        std::cerr << "Failed to read file: " << path << "\n";
        return {};
    }

    return data;
}

struct termios original;

void setRawMode() {
    tcgetattr(STDIN_FILENO, &original);
    struct termios t = original;
    t.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &t);
}

void restoreMode() {
    tcsetattr(STDIN_FILENO, TCSANOW, &original);
}

