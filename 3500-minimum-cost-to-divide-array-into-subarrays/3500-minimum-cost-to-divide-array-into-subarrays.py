class Solution(object):
    def minimumCost(self, nums, cost, k):
        n = len(nums)
        S = [0] * (n + 1)
        C = [0] * (n + 1)
        for i in range(n):
            S[i + 1] = S[i] + nums[i]
            C[i + 1] = C[i] + cost[i]
        dp = [float('inf')] * (n + 1)
        dp[0] = 0
        for i in range(1, n + 1):
            for j in range(i):
                curr = dp[j] + S[i] * (C[i] - C[j]) + k * (C[n] - C[j])
                if curr < dp[i]:
                    dp[i] = curr   
        return dp[n]