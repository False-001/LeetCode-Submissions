#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Removed explicit MAX/MIN definitions to prevent conflict with GLib macros

/**
 * Note: The returned array must be allocated, assume caller calls free().
 */
char** maxNumOfSubstrings(char* s, int* returnSize) {
    int n = strlen(s);
    int left[26];
    int right[26];
    
    for (int i = 0; i < 26; i++) {
        left[i] = n;
        right[i] = -1;
    }
    
    // Step 1: Track leftmost and rightmost index for each character
    for (int i = 0; i < n; i++) {
        int idx = s[i] - 'a';
        left[idx] = MIN(left[idx], i);
        right[idx] = MAX(right[idx], i);
    }
    
    // Arrays to store our candidate valid intervals
    int valid_starts[26];
    int valid_ends[26];
    int interval_count = 0;
    
    // Step 2: Generate valid intervals using a dynamic expansion strategy
    for (int i = 0; i < 26; i++) {
        if (left[i] == n) continue; // Character does not exist in s
        
        int l = left[i];
        int r = right[i];
        int is_valid = 1;
        
        for (int j = l; j <= r; j++) {
            int idx = s[j] - 'a';
            // If an inner character appears before our starting boundary, 
            // this interval cannot form a valid substring on its own
            if (left[idx] < l) {
                is_valid = 0;
                break;
            }
            r = MAX(r, right[idx]);
        }
        
        if (is_valid) {
            valid_starts[interval_count] = l;
            valid_ends[interval_count] = r;
            interval_count++;
        }
    }
    
    // Sort intervals primarily by ending position, and secondarily by length
    for (int i = 0; i < interval_count - 1; i++) {
        for (int j = i + 1; j < interval_count; j++) {
            if (valid_ends[i] > valid_ends[j] || 
               (valid_ends[i] == valid_ends[j] && (valid_ends[i] - valid_starts[i]) > (valid_ends[j] - valid_starts[j]))) {
                int temp_s = valid_starts[i];
                valid_starts[i] = valid_starts[j];
                valid_starts[j] = temp_s;
                
                int temp_e = valid_ends[i];
                valid_ends[i] = valid_ends[j];
                valid_ends[j] = temp_e;
            }
        }
    }
    
    // Step 3: Greedy selection of non-overlapping intervals
    char** result = (char**)malloc(sizeof(char*) * 26);
    int count = 0;
    int last_end = -1;
    
    for (int i = 0; i < interval_count; i++) {
        if (valid_starts[i] > last_end) {
            int len = valid_ends[i] - valid_starts[i] + 1;
            // FIXED: Cast allocation to (char*) instead of (char**)
            result[count] = (char*)malloc(sizeof(char) * (len + 1));
            strncpy(result[count], s + valid_starts[i], len);
            result[count][len] = '\0';
            
            last_end = valid_ends[i];
            count++;
        }
    }
    
    *returnSize = count;
    return result;
}