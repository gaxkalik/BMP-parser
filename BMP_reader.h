#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdint>
#include <stdexcept>
#include <random> 
#include <chrono> 

using std::string;
using std::cin;
using std::cout;
using std::endl;

struct BMPHeaders 
{
            // BMPFileHeader fields (14 bytes)
    uint16_t fileType;          // Signature: must be 0x4D42 ('BM')
    uint32_t fileSize;          // Size of the file in bytes
    uint16_t reserved1;         // Reserved; must be 0
    uint16_t reserved2;         // Reserved; must be 0
    uint32_t offsetData;        // Offset to the start of the pixel data

            // BMPInfoHeader fields (40 bytes)
    uint32_t size;              // Size of the BITMAPINFOHEADER itself (should be 40)
    int32_t width;              // Width of the image in pixels
    int32_t height;             // Height of the image in pixels
    uint16_t planes;            // Number of color planes; must be 1
    uint16_t bitCount;          // Number of bits per pixel
    uint32_t compression;       // Compression type
    uint32_t sizeImage;         // Size of the image data
    int32_t xPixelsPerMeter;    //DPI for x
    int32_t yPixelsPerMeter;    //DPI for y
    uint32_t colorsUsed;        //Number of colors in the color palette used
    uint32_t colorsImportant;   //Number of important colors. 0 means all colors are important
};

class BMPImage 
{
    int m_width;
    int m_height;
    uint16_t m_bitCount;
    std::vector<uint8_t> m_pixelData;

    void setPixel(int x, int y, uint8_t r, uint8_t g, uint8_t b);
    void drawLine(int x1, int y1, int x2, int y2);

    public:
        BMPImage() : m_width(0), m_height(0), m_bitCount(0) {}

        void read(const string& filename);
        void save(const string& filename);
        void display() const;
        void drawCross();
        void createRandomBWImage(int width, int height);
};
