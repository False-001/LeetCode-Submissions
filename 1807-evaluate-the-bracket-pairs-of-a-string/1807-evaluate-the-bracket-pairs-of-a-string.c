#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Comparison function to sort knowledge by key alphabetically
int comparePairs(const void* a, const void* b) {
    char*** pairA = (char***)a;
    char*** pairB = (char***)b;
    return strcmp((*pairA)[0], (*pairB)[0]);
}

// Binary search to find the value corresponding to a key
const char* findValue(char*** knowledge, int knowledgeSize, const char* key) {
    int low = 0;
    int high = knowledgeSize - 1;
    
    while (low <= high) {
        int mid = low + (high - low) / 2;
        int cmp = strcmp(knowledge[mid][0], key);
        
        if (cmp == 0) {
            return knowledge[mid][1];
        } else if (cmp < 0) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return "?"; // Return "?" if the key is not found
}

char* evaluate(char* s, char*** knowledge, int knowledgeSize, int* knowledgeColSize) {
    // 1. Sort the knowledge base for binary search lookups
    qsort(knowledge, knowledgeSize, sizeof(char**), comparePairs);
    
    int len = strlen(s);
    
    // 2. Allocate a dynamic buffer for the result string
    // In the worst case, a key like "(a)" might map to a very long value.
    // We start with a reasonable size and expand it dynamically if needed.
    int capacity = len * 2 + 100;
    char* result = (char*)malloc(capacity * sizeof(char));
    int resIdx = 0;
    
    char keyBuffer[1001]; // Constraint: max key length is typically small
    
    for (int i = 0; s[i] != '\0'; i++) {
        // Expand result buffer if running out of space
        if (resIdx >= capacity - 1005) { 
            capacity *= 2;
            result = (char*)realloc(result, capacity * sizeof(char));
        }
        
        if (s[i] == '(') {
            int keyIdx = 0;
            i++; // Skip '('
            
            // Extract the key inside the brackets
            while (s[i] != ')' && s[i] != '\0') {
                keyBuffer[keyIdx++] = s[i++];
            }
            keyBuffer[keyIdx] = '\0';
            
            // Look up the value in the sorted knowledge array
            const char* val = findValue(knowledge, knowledgeSize, keyBuffer);
            
            // Append the value to the result string
            while (*val != '\0') {
                result[resIdx++] = *val++;
            }
        } else {
            // Append regular characters directly
            result[resIdx++] = s[i];
        }
    }
    
    result[resIdx] = '\0';
    return result;
}