#include "newton_fractal_ispc.h"
#include <vector>
#include <iostream>
#include <fstream>
#include <chrono>
#include <cmath>
#include <string>
#include <algorithm>
#include <iomanip>

struct RGB {
    unsigned char r, g, b;
};

// Conversion HSV to RGB for color mapping
RGB hsv_to_rgb(float h, float s, float v) {
    float c = v * s;
    float x = c * (1 - abs(fmod(h / 60.0f, 2) - 1));
    float m = v - c;
    
    float r, g, b;
    
    if (h >= 0 && h < 60) {
        r = c; g = x; b = 0;
    } else if (h >= 60 && h < 120) {
        r = x; g = c; b = 0;
    } else if (h >= 120 && h < 180) {
        r = 0; g = c; b = x;
    } else if (h >= 180 && h < 240) {
        r = 0; g = x; b = c;
    } else if (h >= 240 && h < 300) {
        r = x; g = 0; b = c;
    } else {
        r = c; g = 0; b = x;
    }
    
    RGB result;
    result.r = static_cast<unsigned char>((r + m) * 255);
    result.g = static_cast<unsigned char>((g + m) * 255);
    result.b = static_cast<unsigned char>((b + m) * 255);
    
    return result;
}

// Save Newton fractal image with hue=root, brightness=iteration speed
void saveNewtonFractal(const char* filename, int width, int height, 
                      const int* roots, const int* iterations, 
                      int n, int maxIters) {
    std::ofstream file(filename, std::ios::binary);
    file << "P6\n" << width << " " << height << "\n255\n";
    
    for (int i = 0; i < width * height; ++i) {
        int rootIndex = roots[i];
        int iterCount = iterations[i];
        
        RGB color;
        
        if (rootIndex == -1) {
            color = {0, 0, 0};
        } else {
        
            float hue = (360.0f * rootIndex) / n;
            
            float saturation = 1.0f;
            
            float brightness = 1.0f - (static_cast<float>(iterCount) / maxIters);
            brightness = std::max(0.1f, brightness); // Minimum brightness for visibility
            
            color = hsv_to_rgb(hue, saturation, brightness);
        }
        
        file.put(color.r);
        file.put(color.g);
        file.put(color.b);
    }
    file.close();
    std::cout << "Newton fractal saved to " << filename << std::endl;
}

// Calculate n-th roots of unity (roots of z^n = 1)
std::vector<float> calculateNthRootsRe(int n) {
    std::vector<float> roots(n);
    
    for (int k = 0; k < n; ++k) {
        double angle = 2.0 * M_PI * k / n;
        roots[k] = static_cast<float>(cos(angle));
    }
    return roots;
}

std::vector<float> calculateNthRootsIm(int n) {
    std::vector<float> roots(n);
    
    for (int k = 0; k < n; ++k) {
        double angle = 2.0 * M_PI * k / n;
        roots[k] = static_cast<float>(sin(angle));
    }
    return roots;
}

void printUsage(const char* programName) {
    std::cout << "Usage: " << programName << " <n>" << std::endl;
    std::cout << "  n: degree of polynomial (z^n - 1 = 0), must be >= 2" << std::endl;
    std::cout << "Examples:" << std::endl;
    std::cout << "  " << programName << " 3    # Classic Newton fractal (z^3 - 1)" << std::endl;
    std::cout << "  " << programName << " 5    # Fifth-degree Newton fractal (z^5 - 1)" << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printUsage(argv[0]);
        return 1;
    }
    
    int n = std::atoi(argv[1]);
    if (n < 2) {
        std::cout << "Error: n must be >= 2" << std::endl;
        printUsage(argv[0]);
        return 1;
    }

    // Configuration
    const int width = 1200;
    const int height = 1200;
    const int size = width * height;
    const int maxIters = 80;
    const float tolerance = 1e-6f;
    
    // Complex plane bounds for visualization
    const float min_re = -2.0f;
    const float max_re = 2.0f;
    const float min_im = -2.0f;
    const float max_im = 2.0f;

    // coords
    std::vector<int> coordsX(size);
    std::vector<int> coordsY(size);
    for (int k = 0; k < size; ++k) {
        coordsX[k] = k % width;
        coordsY[k] = k / width;
    }

    // Calculate the n-th roots of unity
    std::vector<float> rootsRe = calculateNthRootsRe(n);
    std::vector<float> rootsIm = calculateNthRootsIm(n);

    std::cout << "\nRoots of z^" << n << " = 1:" << std::endl;
    for (int k = 0; k < n; ++k) {
        std::cout << "Root " << k << ": " << std::fixed << std::setprecision(6) 
                  << rootsRe[k] << " + " << rootsIm[k] << "i" << std::endl;
    }

    // Output arrays
    std::vector<int> output_roots(size, -1);
    std::vector<int> output_iters(size, 0);

    std::cout << "\nComputing Newton fractal..." << std::endl;
    auto start = std::chrono::high_resolution_clock::now();

    // Call ISPC parallel function
    newton_fractal(size, maxIters, tolerance, n,
                   rootsRe.data(), rootsIm.data(),
                   coordsX.data(), coordsY.data(),
                   output_roots.data(), output_iters.data(),
                   width, height, n,
                   min_re, max_re, min_im, max_im);

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    // Save the fractal image
    std::string filename = "newton_z" + std::to_string(n) + "_fractal.ppm";
    saveNewtonFractal(filename.c_str(), width, height, 
                     output_roots.data(), output_iters.data(), 
                     n, maxIters);

    std::cout << "\nParallel computation completed in " << duration.count() << " ms" << std::endl;

}
