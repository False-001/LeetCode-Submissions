class Solution {
    public int lengthOfLongestSubstring(String s) 
    {
        // Map to store the most recent index of each character
        HashMap<Character, Integer> charMap = new HashMap<>();
        int maxLength = 0;
        int left = 0; // Left boundary of the sliding window
        
        for (int right = 0; right < s.length(); right++) {
            char currentChar = s.charAt(right);
            
            // If the character is a duplicate inside our current window, move the left boundary
            if (charMap.containsKey(currentChar)) {
                left = Math.max(left, charMap.get(currentChar) + 1);
            }
            
            // Update or insert the character's latest index position
            charMap.put(currentChar, right);
            
            // Calculate the current window size and update the maximum length found
            maxLength = Math.max(maxLength, right - left + 1);
        }
        
        return maxLength;
    }
}