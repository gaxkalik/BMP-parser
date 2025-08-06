#include "BMP_reader.h"

int main() 
{
    string inputFilename;
    string outputFilename;
    char choice;

    cout << "Do you want to (R)ead an existing BMP or (G)enerate a new random B&W image? (R/G): ";
    cin >> choice;

    if (choice == 'R' || choice == 'r') 
    {
        cout << ">> Enter input BMP file name: ";
        cin >> inputFilename;

        BMPImage image;
        try 
        {
            image.read(inputFilename);
            cout << "\nOriginal image:" << endl;
            image.display();

            cout << "\nDrawing cross..." << endl;
            image.drawCross();

            cout << "\nModified image:" << endl;
            image.display();

            cout << "\n>> Enter output BMP file name: ";
            cin >> outputFilename;

            image.save(outputFilename);
            cout << "Image saved successfully to " << outputFilename << endl;
        } 
        catch (const std::exception& e) 
        {
            std::cerr << "Error: " << e.what() << endl;
            return 1;
        }
    } 
    else if (choice == 'G' || choice == 'g') 
    {
        int width, height;
        cout << "Enter desired width for the random image: ";
        cin >> width;
        cout << "Enter desired height for the random image: ";
        cin >> height;
        cout << ">> Enter output BMP file name for the random image: ";
        cin >> outputFilename;

        BMPImage randomImage;
        try 
        {
            randomImage.createRandomBWImage(width, height);
            cout << "\nGenerated random B&W image:" << endl;
            randomImage.display();
            randomImage.save(outputFilename);
            cout << "Random B&W image saved successfully to " << outputFilename << endl;
        } 
        catch (const std::exception& e) 
        {
            std::cerr << "Error: " << e.what() << endl;
            return 1;
        }
    } 
    else 
    {
        cout << "Invalid choice. Exiting." << endl;
        return 1;
    }

    return 0;
}