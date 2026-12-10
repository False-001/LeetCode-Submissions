class Solution(object):
    def arrayChange(self, nums, operations):
        pos = {num: i for i, num in enumerate(nums)}
        for old_val, new_val in operations:
            idx = pos[old_val]
            nums[idx] = new_val
            pos[new_val] = idx
            del pos[old_val]
        return nums