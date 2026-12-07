#include <stdlib.h>

typedef struct {
    int r;
    int c;
} Point;

int orangesRotting(int** grid, int gridSize, int* gridColSize) {
    if (gridSize == 0 || gridColSize == NULL) return -1;
    
    int rows = gridSize;
    int cols = gridColSize[0];
    int freshCount = 0;
    
    // Allocate queue memory based on maximum possible elements
    int maxCells = rows * cols;
    Point* queue = (Point*)malloc(maxCells * sizeof(Point));
    int head = 0, tail = 0;
    
    // Step 1: Scan grid for fresh and rotten oranges
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (grid[r][c] == 2) {
                queue[tail++] = (Point){r, c};
            } else if (grid[r][c] == 1) {
                freshCount++;
            }
        }
    }
    
    // If there are no fresh oranges initially, 0 minutes are needed
    if (freshCount == 0) {
        free(queue);
        return 0;
    }
    
    int minutes = 0;
    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    
    // Step 2: Multi-source BFS
    while (head < tail && freshCount > 0) {
        int levelSize = tail - head;
        bool rottedAnyThisMinute = false;
        
        for (int i = 0; i < levelSize; i++) {
            Point curr = queue[head++];
            
            for (int d = 0; d < 4; d++) {
                int nr = curr.r + directions[d][0];
                int nc = curr.c + directions[d][1];
                
                // Check boundaries and if adjacent cell contains a fresh orange
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == 1) {
                    grid[nr][nc] = 2; // Infect the orange
                    freshCount--;
                    queue[tail++] = (Point){nr, nc};
                    rottedAnyThisMinute = true;
                }
            }
        }
        
        if (rottedAnyThisMinute) {
            minutes++;
        }
    }
    
    free(queue);
    
    // Step 3: Check if any fresh orange isolated from rot remains
    return (freshCount == 0) ? minutes : -1;
}