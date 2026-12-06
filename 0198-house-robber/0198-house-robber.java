class Solution {
    public int rob(int[] nums) {
        if (nums == null || nums.length == 0) {
            return 0;
        }
        if (nums.length == 1) {
            return nums[0];
        }
        
        int prev2 = 0; // Max money rob value up to 2 houses ago
        int prev1 = 0; // Max money rob value up to 1 house ago
        
        for (int num : nums) {
            // Decide whether to rob the current house or skip it
            int current = Math.max(prev1, prev2 + num);
            prev2 = prev1;
            prev1 = current;
        }
        
        return prev1;
    }
}
