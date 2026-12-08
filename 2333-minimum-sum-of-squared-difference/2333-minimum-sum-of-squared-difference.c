#include <stdlib.h>
#include <math.h>
long long minSumSquareDiff(int* nums1, int nums1Size, int* nums2, int nums2Size, int k1, int k2) {
    long long k = (long long)k1 + k2;
    int max_diff = 0;
    for (int i = 0; i < nums1Size; i++) {
        int diff = abs(nums1[i] - nums2[i]);
        if (diff > max_diff) {
            max_diff = diff;
        }
    }
    if (max_diff == 0) return 0;
    int* count = (int*)calloc(max_diff + 1, sizeof(int));
    for (int i = 0; i < nums1Size; i++) {
        count[abs(nums1[i] - nums2[i])]++;
    }
    for (int d = max_diff; d > 0; d--) {
        if (count[d] > 0) {
            long long take = (k < count[d]) ? k : count[d];
            
            count[d] -= take;
            count[d - 1] += take;
            k -= take;
            
            if (k == 0) break;
        }
    }
    long long total_sum = 0;
    for (int d = 1; d <= max_diff; d++) {
        if (count[d] > 0) {
            total_sum += (long long)count[d] * d * d;
        }
    }
    free(count);
    return total_sum;
}