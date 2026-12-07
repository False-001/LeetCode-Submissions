class Solution(object):
    def distinctSubseqII(self, s):
        """
        :type s: str
        :rtype: int
        """
        MOD = 10**9 + 7
        
        # dp array to store the number of subsequences ending with each letter (a-z)
        dp = [0] * 26
        
        # Track the total number of distinct subsequences across all ending letters
        total_sum = 0
        
        for char in s:
            index = ord(char) - ord('a')
            
            # Calculate new subsequences ending with the current character
            new_count = (total_sum + 1) % MOD
            
            # Update the total_sum by removing the old dp[index] and adding the new_count
            total_sum = (total_sum - dp[index] + new_count) % MOD
            
            # Update the dp array for the current character
            dp[index] = new_count
            
        return total_sum
        