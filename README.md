# BMP Console Image Processor

This project is a task from **Effective Mobile** it is a C++ console application designed to read, display, modify, and save Bitmap (BMP) image files. It specifically focuses on 24-bit and 32-bit black and white BMP images. The application can also generate a random black and white BMP image.

---

## Features

* **BMP File Reading:** Reads 24-bit and 32-bit uncompressed BMP files.

* **Console Display:** Displays the image content in the console using '#' for black pixels and ' ' (space) for white pixels.

* **Cross Drawing:** Draws an 'X' (cross) pattern on the loaded image using Bresenham's line algorithm.

* **BMP File Saving:** Saves the modified or newly generated image to a new BMP file.

* **Random Image Generation:** Creates a new random black and white BMP image of specified dimensions.

* **Error Handling:** Includes basic error handling for file operations and unsupported formats.

---

## File Structure

```bash
├── BMP_parser/
│   ├── BMPImage.h          # Header file for the BMPImage class (class declaration, BMPHeaders struct)
│   ├── BMPImage.cpp        # Implementation file for the BMPImage class (image processing logic)
│   ├── main.cpp            # Main application entry point (user interaction, file handling)
│   └── SampleOutput/       # Directory containing sample input and output BMPs
│       ├── rec1.bmp
│       ├── rec1_X.bmp
│       ├── rec2.bmp
│       ├── rec2_X.bmp
│       ├── sq.bmp
│       └── sqX.bmp
└── README.md               # This README file
```

## How to Build

This project can be compiled using a standard C++ compiler like clang or g++.

1.  **Navigate to the project directory:**

    ```
    cd BMP_parser

    ```

2.  **Compile the source files:**

    ```
    clang main.cpp BMPImage.cpp 

    ```

---

## How to Run

After successful compilation, run the executable from your terminal:

## Sources used
For this project I have used some external sources
- https://en.wikipedia.org/wiki/BMP_file_format
- https://www.youtube.com/watch?v=kpHFFFu9qeU
- https://www.geeksforgeeks.org/dsa/bresenhams-line-generation-algorithm/


## Author

Developed by [Armen Balagyozyan](https://github.com/gaxkalik) — feel free to email me [gaxkalik@gmail.com](mailto:gaxkalik@gmail.com).