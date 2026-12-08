class Solution {
    public int minimumDeletions(int[] nums) {
        int n = nums.length;
        
        // Find the indices of the minimum and maximum elements
        int minIdx = 0;
        int maxIdx = 0;
        for (int i = 1; i < n; i++) {
            if (nums[i] < nums[minIdx]) minIdx = i;
            if (nums[i] > nums[maxIdx]) maxIdx = i;
        }
        
        // Ensure i is always the smaller index and j is the larger index
        int i = Math.min(minIdx, maxIdx);
        int j = Math.max(minIdx, maxIdx);
        
        // Option 1: Remove both elements from the front
        int removeFromFront = j + 1;
        
        // Option 2: Remove both elements from the back
        int removeFromBack = n - i;
        
        // Option 3: Remove the smaller index from the front and the larger from the back
        int removeBothSides = (i + 1) + (n - j);
        
        // Return the absolute minimum deletion count among all 3 strategies
        return Math.min(removeFromFront, Math.min(removeFromBack, removeBothSides));
    }
}
