#include <stdlib.h>

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* canSeePersonsCount(int* heights, int heightsSize, int* returnSize) {
    *returnSize = heightsSize;
    int* answer = (int*)calloc(heightsSize, sizeof(int));
    
    // Allocate memory for the monotonic stack
    int* stack = (int*)malloc(heightsSize * sizeof(int));
    int top = -1; // Stack pointer
    
    // Traverse from right to left
    for (int i = heightsSize - 1; i >= 0; i--) {
        int visibilityCount = 0;
        
        // Pop all elements from the stack that are shorter than the current person
        while (top >= 0 && stack[top] < heights[i]) {
            visibilityCount++;
            top--; // Pop
        }
        
        // If the stack is not empty, the current person can also see the first taller person
        if (top >= 0) {
            visibilityCount++;
        }
        
        // Record the total visible people for person i
        answer[i] = visibilityCount;
        
        // Push the current person's height onto the stack
        stack[++top] = heights[i];
    }
    
    // Clean up auxiliary stack memory
    free(stack);
    
    return answer;
}