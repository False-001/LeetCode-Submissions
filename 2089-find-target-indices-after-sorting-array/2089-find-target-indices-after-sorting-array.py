class Solution(object):
    def targetIndices(self, nums, target):
        less_than_target = 0
        equal_to_target = 0
        
        for num in nums:
            if num < target:
                less_than_target += 1
            elif num == target:
                equal_to_target += 1
        return [i for i in range(less_than_target, less_than_target + equal_to_target)]