class Solution(object):
    def subArrayRanges(self, nums):
        n = len(nums)
        total = 0
        for i in range(n):
            min_val = nums[i]
            max_val = nums[i]
            for j in range(i, n):
                min_val = min(min_val, nums[j])
                max_val = max(max_val, nums[j])
                total += max_val - min_val
        return total