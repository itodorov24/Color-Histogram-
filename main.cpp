/* Program to randomly populate a 2d vector of RGB colors and output a color histogram.
 * Date: September 21
 * Author: Ivaylo
 * Class: CS 250
 */

#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>
#include <ctime>
using namespace std;

// Function to generate a random 32-bit RGB color (0x00RRGGBB)
uint32_t generateRandomColor() {
    uint8_t r = rand() % 256;
    uint8_t g = rand() % 256;
    uint8_t b = rand() % 256;

    // Pack into 32-bit value (RGB only)
    return (r << 16) | (g << 8) | b;
}

// Function to calculate histograms
void calculateHistogram(const vector<vector<uint32_t>> &image,
                        vector<int> &redHist,
                        vector<int> &greenHist,
                        vector<int> &blueHist) {
    for (const auto &row : image) {
        for (uint32_t color : row) {
            uint8_t r = (color >> 16) & 0xFF;
            uint8_t g = (color >> 8) & 0xFF;
            uint8_t b = color & 0xFF;

            redHist[r]++;
            greenHist[g]++;
            blueHist[b]++;
        }
    }
}

// Function to display histogram with bars
void displayHistogram(const vector<int> &hist, const string &colorName) {
    cout << "--- " << colorName << " Channel Histogram ---\n";
    for (int i = 0; i < 256; i++) {
        cout << i << ": ";
        if (hist[i] > 0) {
            for (int j = 0; j < hist[i]; j++) {
                cout << "############"; // 12 '#' per pixel (you can adjust)
            }
            cout << " (" << hist[i] << ")";
        } else {
            cout << "(0)";
        }
        cout << endl;
    }
    cout << endl;
}


int main() {
    srand(static_cast<unsigned int>(time(0)));

    const int ROWS = 10;
    const int COLS = 10;

    // Create 2D vector to hold random color values
    vector<vector<uint32_t>> image_data(ROWS, vector<uint32_t>(COLS));

    // Populate image_data with random colors
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            image_data[i][j] = generateRandomColor();
        }
    }

    // Histograms for R, G, B (256 bins each)
    vector<int> redHist(256, 0);
    vector<int> greenHist(256, 0);
    vector<int> blueHist(256, 0);

    // Calculate histograms
    calculateHistogram(image_data, redHist, greenHist, blueHist);

    // Display histograms
    displayHistogram(redHist, "Red");
    displayHistogram(greenHist, "Green");
    displayHistogram(blueHist, "Blue");

    return 0;
}
