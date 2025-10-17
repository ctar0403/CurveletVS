#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>
#include <chrono>
#include "bmp.hpp"
#include "fdct_usfft.hpp"

using namespace std;
using namespace fdct_usfft_ns;

int main(int argc, char* argv[]) {
    cout << "Curvelet Transform Test Application" << endl;
    cout << "===================================" << endl;

    // Try to load Lena image, fallback to synthetic if not available
    BMP bmp;
    string inputFilename = "Lena.bmp";
    int width, height;

    cout << "Loading Lena image..." << endl;
    bool loaded = bmp.load(inputFilename);

    vector<uint8_t> imageData;
    if (loaded) {
        cout << "Successfully loaded Lena.bmp" << endl;
        width = bmp.getWidth();
        height = bmp.getHeight();
        imageData = bmp.getGrayscaleData();
    } else {
        cout << "Lena.bmp not found, creating synthetic test image..." << endl;
        width = 256;
        height = 256;
        imageData.resize(width * height);

        // Create a simple test pattern
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                // Create a checkerboard pattern
                int pattern = ((x / 32) + (y / 32)) % 2;
                imageData[y * width + x] = pattern * 255;
            }
        }

        bmp.setGrayscaleData(imageData, width, height);
        bmp.save("test_input.bmp");
    }

    // Convert grayscale to complex for curvelet transform
    CpxNumMat inputImage(height, width);
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            double val = imageData[i * width + j] / 255.0;
            inputImage(i, j) = cpx(val, 0.0);
        }
    }

    // Curvelet transform parameters
    int nbscales = 4;      // Number of scales
    int nbangles_coarse = 8; // Number of angles at coarsest scale
    int ac = 0;            // Use wavelet at finest scale

    cout << "Performing forward curvelet transform..." << endl;
    auto start = chrono::high_resolution_clock::now();

    // Forward transform
    vector<vector<CpxNumMat>> coefficients;
    int result = fdct_usfft(height, width, nbscales, nbangles_coarse, ac, inputImage, coefficients);

    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "Forward transform completed in " << duration.count() << " ms" << endl;

    if (result != 0) {
        cerr << "Error in forward transform!" << endl;
        return 1;
    }

    // Apply thresholding to coefficients (simple denoising)
    cout << "Applying coefficient thresholding..." << endl;
    double threshold = 0.1; // Threshold value

    for (size_t s = 0; s < coefficients.size(); ++s) {
        for (size_t w = 0; w < coefficients[s].size(); ++w) {
            CpxNumMat& coeff = coefficients[s][w];
            for (int i = 0; i < coeff.m(); ++i) {
                for (int j = 0; j < coeff.n(); ++j) {
                    cpx val = coeff(i, j);
                    double mag = sqrt(val.real() * val.real() + val.imag() * val.imag());
                    if (mag < threshold) {
                        coeff(i, j) = cpx(0.0, 0.0);
                    }
                }
            }
        }
    }

    cout << "Performing inverse curvelet transform..." << endl;
    start = chrono::high_resolution_clock::now();

    // Inverse transform
    CpxNumMat outputImage(height, width);
    result = ifdct_usfft(height, width, nbscales, nbangles_coarse, ac, coefficients, outputImage);

    end = chrono::high_resolution_clock::now();
    duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "Inverse transform completed in " << duration.count() << " ms" << endl;

    if (result != 0) {
        cerr << "Error in inverse transform!" << endl;
        return 1;
    }

    // Convert back to grayscale and save
    vector<uint8_t> outputGrayscale(width * height);
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            double val = outputImage(i, j).real();
            // Clamp to [0, 1] and convert to [0, 255]
            val = max(0.0, min(1.0, val));
            outputGrayscale[i * width + j] = static_cast<uint8_t>(val * 255.0);
        }
    }

    BMP outputBmp;
    outputBmp.setGrayscaleData(outputGrayscale, width, height);
    outputBmp.save("test_output.bmp");

    cout << "Test completed successfully!" << endl;
    cout << "Input image saved as: test_input.bmp" << endl;
    cout << "Output image saved as: test_output.bmp" << endl;

    return 0;
}