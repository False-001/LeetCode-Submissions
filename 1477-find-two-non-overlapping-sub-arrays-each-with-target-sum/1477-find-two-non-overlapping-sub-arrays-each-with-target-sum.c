#include <limits.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))

int minSumOfLengths(int* arr, int arrSize, int target) {
    // Array to store the minimum length of a valid subarray ending at or before index i
    int* min_len_up_to = (int*)malloc(arrSize * sizeof(int));
    for (int i = 0; i < arrSize; i++) {
        min_len_up_to[i] = INT_MAX;
    }

    int left = 0;
    int current_sum = 0;
    int min_total_sum = INT_MAX;

    for (int right = 0; right < arrSize; right++) {
        current_sum += arr[right];

        // Shrink the window if the sum exceeds target
        while (current_sum > target && left <= right) {
            current_sum -= arr[left];
            left++;
        }

        // If a valid subarray is found
        if (current_sum == target) {
            int current_len = right - left + 1;

            // Check if there is a valid non-overlapping subarray to the left
            if (left > 0 && min_len_up_to[left - 1] != INT_MAX) {
                min_total_sum = MIN(min_total_sum, min_len_up_to[left - 1] + current_len);
            }

            // Update the history array for the current position
            if (right == 0) {
                min_len_up_to[right] = current_len;
            } else {
                min_len_up_to[right] = MIN(min_len_up_to[right - 1], current_len);
            }
        } else {
            // Keep propagating the historical minimum if no target found at 'right'
            if (right > 0) {
                min_len_up_to[right] = min_len_up_to[right - 1];
            }
        }
    }

    free(min_len_up_to);

    return (min_total_sum == INT_MAX) ? -1 : min_total_sum;
}