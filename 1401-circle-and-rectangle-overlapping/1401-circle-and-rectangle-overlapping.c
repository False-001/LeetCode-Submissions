#include <stdbool.h>

// Helper macro to find the minimum and maximum
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

bool checkOverlap(int radius, int xCenter, int yCenter, int x1, int y1, int x2, int y2) {
    // Find the closest point on the rectangle to the circle's center
    int closestX = MAX(x1, MIN(xCenter, x2));
    int closestY = MAX(y1, MIN(yCenter, y2));
    
    // Calculate the distance vector from the center to this closest point
    int distX = xCenter - closestX;
    int distY = yCenter - closestY;
    
    // Return true if the squared distance is less than or equal to the squared radius
    return (distX * distX + distY * distY) <= (radius * radius);
}
