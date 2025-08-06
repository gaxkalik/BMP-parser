#include "BMP_reader.h"

// Read a BMP file from the specified path
void BMPImage::read(const string& filename)
{
    std::ifstream file(filename, std::ios::binary);

    if (!file.is_open())    throw std::runtime_error("Could not open file: " + filename);

    BMPHeaders headers;
    
    file.read(reinterpret_cast<char*>(&headers.fileType), sizeof(headers.fileType));               // Reads the 'fileType' field (2 bytes) from the file.
    file.read(reinterpret_cast<char*>(&headers.fileSize), sizeof(headers.fileSize));               // Reads the 'fileSize' field (4 bytes) from the file into 'headers.fileSize'.
    file.read(reinterpret_cast<char*>(&headers.reserved1), sizeof(headers.reserved1));             // Reads 'reserved1' (2 bytes).
    file.read(reinterpret_cast<char*>(&headers.reserved2), sizeof(headers.reserved2));             // Reads 'reserved2' (2 bytes).
    file.read(reinterpret_cast<char*>(&headers.offsetData), sizeof(headers.offsetData));           // Reads 'offsetData' (4 bytes), which indicates where the pixel data starts.
    file.read(reinterpret_cast<char*>(&headers.size), sizeof(headers.size));                       // Reads the 'size' field (4 bytes) of the info header (should be 40).
    file.read(reinterpret_cast<char*>(&headers.width), sizeof(headers.width));                     // Reads the 'width' field (4 bytes) of the image.
    file.read(reinterpret_cast<char*>(&headers.height), sizeof(headers.height));                   // Reads the 'height' field (4 bytes) of the image.
    file.read(reinterpret_cast<char*>(&headers.planes), sizeof(headers.planes));                   // Reads 'planes' (2 bytes).
    file.read(reinterpret_cast<char*>(&headers.bitCount), sizeof(headers.bitCount));               // Reads 'bitCount' (2 bytes), indicating bits per pixel.
    file.read(reinterpret_cast<char*>(&headers.compression), sizeof(headers.compression));         // Reads 'compression' (4 bytes).
    file.read(reinterpret_cast<char*>(&headers.sizeImage), sizeof(headers.sizeImage));             // Reads 'sizeImage' (4 bytes).
    file.read(reinterpret_cast<char*>(&headers.xPixelsPerMeter), sizeof(headers.xPixelsPerMeter)); // Reads 'xPixelsPerMeter' (4 bytes).
    file.read(reinterpret_cast<char*>(&headers.yPixelsPerMeter), sizeof(headers.yPixelsPerMeter)); // Reads 'yPixelsPerMeter' (4 bytes).
    file.read(reinterpret_cast<char*>(&headers.colorsUsed), sizeof(headers.colorsUsed));           // Reads 'colorsUsed' (4 bytes).
    file.read(reinterpret_cast<char*>(&headers.colorsImportant), sizeof(headers.colorsImportant)); // Reads 'colorsImportant' (4 bytes).

    if (headers.fileType != 0x4D42) throw std::runtime_error("File is not a valid BMP file.");
    m_width = headers.width;
    m_height = headers.height;
    m_bitCount = headers.bitCount;
    if (m_bitCount != 24 && m_bitCount != 32)   throw std::runtime_error("Unsupported BMP format. Only 24-bit and 32-bit are supported.");

    file.seekg(headers.offsetData, 0);                                                            // Moves the file's read pointer to the offsetData position.
    int rowStep = (m_width * (m_bitCount / 8) + 3) & ~3;                                          // Calculates the total number of bytes that a single row of pixel data occupies in the file, including any padding
    m_pixelData.resize(rowStep * m_height);  
    file.read(reinterpret_cast<char*>(m_pixelData.data()), m_pixelData.size());                   // Reads the entire block of raw pixel data from the file into the 'm_pixelData' vector.
    
    file.close();
}

// Save the current pixel data to a new BMP file
void BMPImage::save(const string& filename)
{
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open())    throw std::runtime_error("Could not create file for saving: " + filename);
    int rowStep = (m_width * (m_bitCount / 8) + 3) & ~3;
    uint32_t imageSize = rowStep * m_height;
    uint32_t fileSize = 14 + 40 + imageSize;    // FileHeader (14) + InfoHeader (40) + PixelData
    
    BMPHeaders headers = {};
    headers.fileType = 0x4D42;
    headers.fileSize = fileSize;
    headers.reserved1 = 0;
    headers.reserved2 = 0;
    headers.offsetData = 14 + 40;               // Size of FileHeader + InfoHeader

    headers.size = 40;                          // Size of the BITMAPINFOHEADER
    headers.width = m_width;
    headers.height = m_height; 
    headers.planes = 1;
    headers.bitCount = m_bitCount;
    headers.compression = 0; 
    headers.sizeImage = imageSize;
    headers.xPixelsPerMeter = 2835; 
    headers.yPixelsPerMeter = 2835; 
    headers.colorsUsed = 0;
    headers.colorsImportant = 0;

    file.write(reinterpret_cast<const char*>(&headers.fileType), sizeof(headers.fileType));
    file.write(reinterpret_cast<const char*>(&headers.fileSize), sizeof(headers.fileSize));
    file.write(reinterpret_cast<const char*>(&headers.reserved1), sizeof(headers.reserved1));
    file.write(reinterpret_cast<const char*>(&headers.reserved2), sizeof(headers.reserved2));
    file.write(reinterpret_cast<const char*>(&headers.offsetData), sizeof(headers.offsetData));

    file.write(reinterpret_cast<const char*>(&headers.size), sizeof(headers.size));
    file.write(reinterpret_cast<const char*>(&headers.width), sizeof(headers.width));
    file.write(reinterpret_cast<const char*>(&headers.height), sizeof(headers.height));
    file.write(reinterpret_cast<const char*>(&headers.planes), sizeof(headers.planes));
    file.write(reinterpret_cast<const char*>(&headers.bitCount), sizeof(headers.bitCount));
    file.write(reinterpret_cast<const char*>(&headers.compression), sizeof(headers.compression));
    file.write(reinterpret_cast<const char*>(&headers.sizeImage), sizeof(headers.sizeImage));
    file.write(reinterpret_cast<const char*>(&headers.xPixelsPerMeter), sizeof(headers.xPixelsPerMeter));
    file.write(reinterpret_cast<const char*>(&headers.yPixelsPerMeter), sizeof(headers.yPixelsPerMeter));
    file.write(reinterpret_cast<const char*>(&headers.colorsUsed), sizeof(headers.colorsUsed));
    file.write(reinterpret_cast<const char*>(&headers.colorsImportant), sizeof(headers.colorsImportant));

    file.write(reinterpret_cast<const char*>(m_pixelData.data()), m_pixelData.size());

    file.close();
}

// Display the image in the console. 
void BMPImage::display() const
{
    if (m_pixelData.empty()) 
    {
        cout << "Image data is empty." << endl;
        return;
    }

    cout << "Displaying image (" << m_width << "x" << m_height << "):" << endl;

    int bytesPerPixel = m_bitCount / 8;
    int rowStep = (m_width * bytesPerPixel + 3) & ~3;

        for (int y = m_height - 1; y >= 0; --y) 
    {
        for (int x = 0; x < m_width; ++x) 
        {
           const uint8_t* pixelColor = &m_pixelData.at(y * rowStep + x * bytesPerPixel);
            
            if (*pixelColor == 0 && *(pixelColor+1) == 0 && *(pixelColor+2) == 0)   cout << '#';
            else                                                                    cout << ' ';
        }
        cout << endl;
    }
}

// Draw a cross (X) on the image
void BMPImage::drawCross() 
{
    if (m_pixelData.empty())    throw std::runtime_error("Cannot draw on an empty image.");

    int x2 = m_width - 1;
    int y2 = m_height - 1;

    drawLine(0, y2, x2, 0); 
    drawLine(x2, y2, 0, 0);
}

// Create a random black and white image
void BMPImage::createRandomBWImage(int width, int height) 
{
    m_width = width;
    m_height = height;
    m_bitCount = 24; 

    int bytesPerPixel = m_bitCount / 8;
    int rowStep = (m_width * bytesPerPixel + 3) & ~3;
    m_pixelData.resize(rowStep * m_height);

    std::mt19937_64 rng(std::chrono::steady_clock::now().time_since_epoch().count());
    std::uniform_int_distribution<int> dist(0, 1); // 0 for black, 1 for white

    for (int y = 0; y < m_height; ++y) 
    {
        for (int x = 0; x < m_width; ++x) 
        {
            if (dist(rng) == 0)     setPixel(x, y, 0, 0, 0);
            else                    setPixel(x, y, 255, 255, 255);
        }
    }
}

// Set a pixel to a specific color (black)
void BMPImage::setPixel(int x, int y, uint8_t r, uint8_t g, uint8_t b) 
{
    if (x < 0 || x >= m_width || y < 0 || y >= m_height)    return; 
   
    int adjustedY = m_height - 1 - y;
    int bytesPerPixel = m_bitCount / 8;
    int rowStep = (m_width * bytesPerPixel + 3) & ~3;    
    size_t index = adjustedY * rowStep + x * bytesPerPixel;

    if (index + bytesPerPixel <= m_pixelData.size()) 
    {
        m_pixelData[index + 0] = b;
        m_pixelData[index + 1] = g;
        m_pixelData[index + 2] = r;
        if (bytesPerPixel == 4) m_pixelData[index + 3] = 255;

    }
}

// Bresenham line algorithm
void BMPImage::drawLine(int x1, int y1, int x2, int y2) 
{
    int dx = std::abs(x2 - x1);
    int dy = std::abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1; 
    int sy = (y1 < y2) ? 1 : -1; 
    int err = dx - dy; 

    while (true) 
    {
        setPixel(x1, y1, 0, 0, 0); 

        if (x1 == x2 && y1 == y2)   break; 

        int e2 = 2 * err;
        if (e2 > -dy) 
        { 
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) 
        { 
            err += dx;
            y1 += sy;
        }
    }
}
