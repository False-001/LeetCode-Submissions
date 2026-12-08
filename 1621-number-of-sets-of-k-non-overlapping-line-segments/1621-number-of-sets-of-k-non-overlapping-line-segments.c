#include <stdio.h>
#include <string.h>

int numberOfSets(int n, int k) {
    long long MOD = 1000000007;

    // dp[j][0] stores ways for j segments when NOT actively extending a segment
    // dp[j][1] stores ways for j segments when actively extending a segment
    long long dp[k + 1][2];
    memset(dp, 0, sizeof(dp));

    // Base case: 0 segments drawn has exactly 1 valid way initially
    dp[0][0] = 1;

    for (int i = 1; i < n; i++) {
        // Temp array to handle transitions for the current point safely
        long long next_dp[k + 1][2];
        memset(next_dp, 0, sizeof(next_dp));

        for (int j = 0; j <= k; j++) {
            // State 0: Not extending a segment
            // 1. We skip point `i` entirely -> takes from previous state 0
            // 2. We choose to stop an active segment at point `i` -> takes from previous state 1
            next_dp[j][0] = (dp[j][0] + dp[j][1]) % MOD;

            if (j > 0) {
                // State 1: Actively drawing/extending a segment
                // 1. Start a BRAND NEW segment from point `i-1` to `i` -> takes from dp[j-1][0]
                // 2. Continue extending the current segment from before -> takes from dp[j][1]
                // 3. Start a brand new consecutive segment touching the endpoint directly -> takes from dp[j-1][1]
                next_dp[j][1] = (dp[j - 1][0] + dp[j][1] + dp[j - 1][1]) % MOD;
            }
        }
        // Copy back the calculated values to the primary array
        memcpy(dp, next_dp, sizeof(dp));
    }

    // The answer is the sum of both active and completed paths for exactly k segments
    return (int)((dp[k][0] + dp[k][1]) % MOD);
}