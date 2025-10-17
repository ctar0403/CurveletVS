#include "bmp.hpp"
#include <algorithm>

BMP::BMP() {
}

BMP::~BMP() {
}

void BMP::calculateRowStride() {
    rowStride = (infoHeader.width * infoHeader.bitCount + 31) / 32 * 4;
}

bool BMP::load(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "Error: Cannot open file " << filename << std::endl;
        return false;
    }

    // Read file header
    file.read(reinterpret_cast<char*>(&fileHeader), sizeof(BMPFileHeader));
    if (fileHeader.fileType != 0x4D42) {
        std::cerr << "Error: Not a BMP file" << std::endl;
        return false;
    }

    // Read info header
    file.read(reinterpret_cast<char*>(&infoHeader), sizeof(BMPInfoHeader));

    // Check if it's uncompressed 24-bit BMP
    if (infoHeader.compression != 0 || infoHeader.bitCount != 24) {
        std::cerr << "Error: Only uncompressed 24-bit BMP files are supported" << std::endl;
        return false;
    }

    calculateRowStride();

    // Seek to pixel data
    file.seekg(fileHeader.offsetData, std::ios::beg);

    // Read pixel data
    data.resize(rowStride * std::abs(infoHeader.height));
    file.read(reinterpret_cast<char*>(data.data()), data.size());

    file.close();
    return true;
}

bool BMP::save(const std::string& filename) const {
    std::ofstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "Error: Cannot create file " << filename << std::endl;
        return false;
    }

    // Write file header
    BMPFileHeader header = fileHeader;
    header.fileSize = sizeof(BMPFileHeader) + sizeof(BMPInfoHeader) + data.size();
    file.write(reinterpret_cast<const char*>(&header), sizeof(BMPFileHeader));

    // Write info header
    file.write(reinterpret_cast<const char*>(&infoHeader), sizeof(BMPInfoHeader));

    // Write pixel data
    file.write(reinterpret_cast<const char*>(data.data()), data.size());

    file.close();
    return true;
}

std::vector<uint8_t> BMP::getGrayscaleData() const {
    std::vector<uint8_t> grayscale;
    int height = std::abs(infoHeader.height);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < infoHeader.width; ++x) {
            int dataIndex = y * rowStride + x * 3;
            uint8_t b = data[dataIndex];
            uint8_t g = data[dataIndex + 1];
            uint8_t r = data[dataIndex + 2];

            // Convert to grayscale using luminance formula
            uint8_t gray = static_cast<uint8_t>(0.299 * r + 0.587 * g + 0.114 * b);
            grayscale.push_back(gray);
        }
    }

    return grayscale;
}

void BMP::setGrayscaleData(const std::vector<uint8_t>& grayscaleData, int width, int height) {
    infoHeader.width = width;
    infoHeader.height = height;
    infoHeader.bitCount = 24;
    infoHeader.sizeImage = 0;
    calculateRowStride();

    data.resize(rowStride * height);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int dataIndex = y * rowStride + x * 3;
            uint8_t gray = grayscaleData[y * width + x];

            // Set RGB values to the grayscale value
            data[dataIndex] = gray;     // B
            data[dataIndex + 1] = gray; // G
            data[dataIndex + 2] = gray; // R
        }
    }

    fileHeader.offsetData = sizeof(BMPFileHeader) + sizeof(BMPInfoHeader);
}