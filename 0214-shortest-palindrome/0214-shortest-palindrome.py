class Solution(object):
    def shortestPalindrome(self, s):
        if not s:
            return ""
            
        # Reverse the original string
        rev_s = s[::-1]
        
        # Combine strings with a separator to find the longest palindromic prefix
        temp = s + "#" + rev_s
        
        # Build the KMP partial match table (LPS array)
        n = len(temp)
        lps = [0] * n
        
        for i in range(1, n):
            j = lps[i - 1]
            while j > 0 and temp[i] != temp[j]:
                j = lps[j - 1]
            if temp[i] == temp[j]:
                j += 1
            lps[i] = j
            
        # lps[-1] gives the length of the longest palindromic prefix in s
        longest_palindrome_prefix_len = lps[-1]
        
        # Take the suffix that is not part of the palindrome, reverse it, and add to the front
        suffix_to_add = rev_s[:len(s) - longest_palindrome_prefix_len]
        
        return suffix_to_add + s
