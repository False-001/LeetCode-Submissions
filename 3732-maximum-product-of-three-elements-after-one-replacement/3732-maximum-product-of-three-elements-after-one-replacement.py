class Solution(object):
    def maxProduct(self, nums):
        nums.sort()
        n = len(nums)
        p1 = nums[n - 1] * nums[n - 2]
        p2 = nums[0] * nums[1]
        p3 = nums[0] * nums[n - 1]
        best_pair = max(abs(p1), abs(p2), abs(p3))
        return best_pair * 100000