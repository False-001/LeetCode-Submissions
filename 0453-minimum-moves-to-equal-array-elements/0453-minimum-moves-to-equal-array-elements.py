class Solution(object):
    def minMoves(self, nums):
        min_val = min(nums)
        return sum(nums) - len(nums) * min_val