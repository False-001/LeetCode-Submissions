#include <string.h>

// Helper function to count overlapping 1s for a specific shift configuration
int shiftAndCount(int** img1, int** img2, int N, int yShift, int xShift) {
    int count = 0;
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            int img1R = r + yShift;
            int img1C = c + xShift;
            
            // Ensure the shifted index falls within valid bounds of img1
            if (img1R >= 0 && img1R < N && img1C >= 0 && img1C < N) {
                if (img1[img1R][img1C] == 1 && img2[r][c] == 1) {
                    count++;
                }
            }
        }
    }
    return count;
}

int largestOverlap(int** img1, int img1Size, int* img1ColSize, int** img2, int img2Size, int* img2ColSize) {
    int N = img1Size;
    int maxOverlap = 0;
    
    // Shift boundaries span from -(N-1) to (N-1)
    for (int yShift = -N + 1; yShift < N; yShift++) {
        for (int xShift = -N + 1; xShift < N; xShift++) {
            int currentOverlap = shiftAndCount(img1, img2, N, yShift, xShift);
            if (currentOverlap > maxOverlap) {
                maxOverlap = currentOverlap;
            }
        }
    }
    
    return maxOverlap;
}