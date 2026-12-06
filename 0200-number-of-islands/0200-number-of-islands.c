void dfs(char** grid, int r, int c, int numRows, int numCols) {
    // Boundary check and check if the cell is land
    if (r < 0 || r >= numRows || c < 0 || c >= numCols || grid[r][c] != '1') {
        return;
    }

    // Mark current cell as visited by sinking it to water
    grid[r][c] = '0';

    // Explore 4 directional neighbors
    dfs(grid, r - 1, c, numRows, numCols); // Up
    dfs(grid, r + 1, c, numRows, numCols); // Down
    dfs(grid, r, c - 1, numRows, numCols); // Left
    dfs(grid, r, c + 1, numRows, numCols); // Right
}

int numIslands(char** grid, int gridSize, int* gridColSize) {
    if (gridSize == 0 || gridColSize == NULL) {
        return 0;
    }

    int numIslandsCount = 0;
    int numRows = gridSize;
    // Each row could theoretically have a different size in standard C templates, 
    // but in this problem, the grid is a uniform matrix.
    int numCols = gridColSize[0]; 

    for (int r = 0; r < numRows; r++) {
        for (int c = 0; c < numCols; c++) {
            if (grid[r][c] == '1') {
                numIslandsCount++;
                dfs(grid, r, c, numRows, numCols);
            }
        }
    }

    return numIslandsCount;
}