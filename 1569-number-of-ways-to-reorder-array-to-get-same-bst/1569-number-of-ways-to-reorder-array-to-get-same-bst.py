import math

class Solution(object):
    def numOfWays(self, nums):
        """
        :type nums: List[int]
        :rtype: int
        """
        MOD = 10**9 + 7
        
        def dfs(elements):
            if len(elements) <= 2:
                return 1
            
            root = elements[0]
            left = [x for x in elements[1:] if x < root]
            right = [x for x in elements[1:] if x > root]
            
            # Manual combination formula: n! / (k! * (n-k)!)
            n = len(left) + len(right)
            k = len(left)
            interleave_ways = math.factorial(n) // (math.factorial(k) * math.factorial(n - k))
            
            return (interleave_ways * dfs(left) * dfs(right)) % MOD

        return (dfs(nums) - 1) % MOD
