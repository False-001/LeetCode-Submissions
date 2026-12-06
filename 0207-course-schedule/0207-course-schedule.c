#include <stdbool.h>
#include <stdlib.h>

bool canFinish(int numCourses, int** prerequisites, int prerequisitesSize, int* prerequisitesColSize) {
    // Array to track incoming edges for each course
    int* inDegree = (int*)calloc(numCourses, sizeof(int));
    
    // Efficient graph representation arrays
    int* head = (int*)malloc(numCourses * sizeof(int));
    for (int i = 0; i < numCourses; i++) {
        head[i] = -1;
    }
    
    int* next = (int*)malloc(prerequisitesSize * sizeof(int));
    int* to = (int*)malloc(prerequisitesSize * sizeof(int));

    // Step 1: Construct the graph (prerequisites[i][1] -> prerequisites[i][0])
    for (int i = 0; i < prerequisitesSize; i++) {
        int targetCourse = prerequisites[i][0];
        int prereqCourse = prerequisites[i][1];
        
        inDegree[targetCourse]++;
        
        // Link edge in forward star array
        to[i] = targetCourse;
        next[i] = head[prereqCourse];
        head[prereqCourse] = i;
    }

    // Step 2: Initialize a queue array for processing nodes with 0 in-degrees
    int* queue = (int*)malloc(numCourses * sizeof(int));
    int front = 0, rear = 0;

    for (int i = 0; i < numCourses; i++) {
        if (inDegree[i] == 0) {
            queue[rear++] = i;
        }
    }

    // Step 3: Process the courses level-by-level
    int processedCount = 0;
    while (front < rear) {
        int currCourse = queue[front++];
        processedCount++;

        // Visit all courses that depend on the current course
        for (int edge = head[currCourse]; edge != -1; edge = next[edge]) {
            int neighbor = to[edge];
            inDegree[neighbor]--;
            
            if (inDegree[neighbor] == 0) {
                queue[rear++] = neighbor;
            }
        }
    }

    // Step 4: Deallocate allocated dynamic memories safely
    free(inDegree);
    free(head);
    free(next);
    free(to);
    free(queue);

    // If all courses were processed, no cycle exists
    return processedCount == numCourses;
}