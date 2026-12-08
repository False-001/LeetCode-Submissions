#define MAX(a, b) ((a) > (b) ? (a) : (b))

int minOperations(int* nums, int numsSize, int x) {
    int k = 0, l = 0, r = 0, sum = 0, ans = 0;
    for (int i = 0 ; i < numsSize ; i++) {
        k += nums[i];
    }
    k -= x;
    if (k == 0) return numsSize; 
    if (k < 0) return -1; 
    for( ; r < numsSize ; r++) {
        sum += nums[r];
        while (sum > k) {
            sum -= nums[l++];
        }
        if (sum == k) {
            ans = MAX(ans, r - l + 1);
        }
    }
    return ans == 0 ? -1 : numsSize - ans;
}