#ifndef BMP_HPP
#define BMP_HPP

#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include <cstdint>

#pragma pack(push, 1)
struct BMPFileHeader {
    uint16_t fileType{0x4D42};          // File type always BM which is 0x4D42
    uint32_t fileSize{0};               // Size of the file (in bytes)
    uint16_t reserved1{0};              // Reserved, always 0
    uint16_t reserved2{0};              // Reserved, always 0
    uint32_t offsetData{54};            // Start position of pixel data (bytes from the beginning of the file)
};

struct BMPInfoHeader {
    uint32_t size{40};                  // Size of this header (in bytes)
    int32_t width{0};                   // width of bitmap in pixels
    int32_t height{0};                  // height of bitmap in pixels
                                         //       (if positive, bottom-up, if negative, top-down)
    uint16_t planes{1};                 // No. of planes for the target device, this is always 1
    uint16_t bitCount{24};              // No. of bits per pixel
    uint32_t compression{0};            // 0 or 3 - uncompressed. THIS PROGRAM CONSIDERS ONLY UNCOMPRESSED BMP images
    uint32_t sizeImage{0};              // 0 - for uncompressed images
    int32_t xPixelsPerMeter{0};
    int32_t yPixelsPerMeter{0};
    uint32_t colorsUsed{0};             // No. color indexes in the color table. Use 0 for the max number of colors allowed by bit_count
    uint32_t colorsImportant{0};        // No. of colors used for displaying the bitmap. If 0 all colors are required
};
#pragma pack(pop)

class BMP {
public:
    BMP();
    ~BMP();

    bool load(const std::string& filename);
    bool save(const std::string& filename) const;

    int getWidth() const { return infoHeader.width; }
    int getHeight() const { return infoHeader.height; }

    // Get pixel data as grayscale (0-255)
    std::vector<uint8_t> getGrayscaleData() const;

    // Set pixel data from grayscale
    void setGrayscaleData(const std::vector<uint8_t>& data, int width, int height);

    // Get raw RGB data
    const std::vector<uint8_t>& getData() const { return data; }

private:
    BMPFileHeader fileHeader;
    BMPInfoHeader infoHeader;
    std::vector<uint8_t> data;

    uint32_t rowStride{0};
    void calculateRowStride();
};

#endif // BMP_HPP