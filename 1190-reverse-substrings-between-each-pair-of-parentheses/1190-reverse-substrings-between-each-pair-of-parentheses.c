#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* reverseParentheses(char* s) {
    int n = strlen(s);
    
    // Allocate lookup array to store matching bracket indices
    int* pair = (int*)malloc(n * sizeof(int));
    
    // Simulating a stack using an array to find matching pairs
    int* stack = (int*)malloc(n * sizeof(int));
    int top = -1;
    
    // First pass: Link matching parentheses together
    for (int i = 0; i < n; i++) {
        if (s[i] == '(') {
            stack[++top] = i;
        } else if (s[i] == ')') {
            int openIdx = stack[top--];
            pair[openIdx] = i;
            pair[i] = openIdx;
        }
    }
    
    // Allocate space for the final result string
    char* result = (char*)malloc((n + 1) * sizeof(char));
    int resIdx = 0;
    
    // Second pass: Traverse the string using the portal jump method
    int d = 1; // 1 means moving forward, -1 means moving backward
    for (int i = 0; i < n; i += d) {
        if (s[i] == '(' || s[i] == ')') {
            i = pair[i]; // Teleport to the matching parenthesis
            d = -d;      // Reverse the traversal direction
        } else {
            result[resIdx++] = s[i]; // Append regular characters
        }
    }
    
    result[resIdx] = '\0';
    
    // Clean up dynamically allocated helper memory
    free(pair);
    free(stack);
    
    return result;
}