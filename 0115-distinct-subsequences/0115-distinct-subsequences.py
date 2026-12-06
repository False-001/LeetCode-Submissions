class Solution(object):
    def numDistinct(self, s, t):
        """
        :type s: str
        :type t: str
        :rtype: int
        """
        m, n = len(s), len(t)
        
        # dp[j] stores the count of subsequences matching t[:j]
        dp = [0] * (n + 1)
        dp[0] = 1  # Base case: empty string t always has 1 match
        
        for char_s in s:
            # Iterate backwards to use values from the previous iteration
            for j in range(n, 0, -1):
                if char_s == t[j - 1]:
                    dp[j] += dp[j - 1]
                    
        return dp[n]
