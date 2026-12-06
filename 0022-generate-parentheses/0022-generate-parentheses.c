#include <stdlib.h>
#include <string.h>

void backtrack(char** result, int* count, char* current, int open, int close, int n, int index) {
    // Base Case: A valid configuration string of length 2n has been successfully constructed
    if (open == n && close == n) {
        current[index] = '\0';
        result[*count] = (char*)malloc((2 * n + 1) * sizeof(char));
        strcpy(result[*count], current);
        (*count)++;
        return;
    }
    
    // Branch 1: Try adding an open parenthesis if a quota remains
    if (open < n) {
        current[index] = '(';
        backtrack(result, count, current, open + 1, close, n, index + 1);
    }
    
    // Branch 2: Try adding a close parenthesis if it safely balances an existing open one
    if (close < open) {
        current[index] = ')';
        backtrack(result, count, current, open, close + 1, n, index + 1);
    }
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
char** generateParenthesis(int n, int* returnSize) {
    // For n=8, the maximum possible valid combinations is 1430. 2000 elements is completely safe.
    char** result = (char**)malloc(2000 * sizeof(char*));
    char* current = (char*)malloc((2 * n + 1) * sizeof(char));
    *returnSize = 0;
    
    // Start recursive traversal
    backtrack(result, returnSize, current, 0, 0, n, 0);
    
    // Free the local temporary construction string buffer
    free(current);
    
    return result;
}