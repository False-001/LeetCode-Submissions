#include <stdbool.h>
#include <string.h>

// Helper function to check if a substring is a palindrome
bool isPalindrome(const char* s, int left, int right) {
    while (left < right) {
        if (s[left] != s[right]) {
            return false;
        }
        left++;
        right--;
    }
    return true;
}

int maxPalindromes(char* s, int k) {
    int n = strlen(s);
    int count = 0;
    int i = 0;
    
    while (i <= n - k) {
        // 1. Check if a palindrome of length k exists starting at index i
        if (isPalindrome(s, i, i + k - 1)) {
            count++;
            i += k; // Jump past this palindrome
        }
        // 2. Check if a palindrome of length k + 1 exists starting at index i
        else if (i + k < n && isPalindrome(s, i, i + k)) {
            count++;
            i += k + 1; // Jump past this palindrome
        }
        // 3. Move to the next index if no palindrome of length k or k+1 starts here
        else {
            i++;
        }
    }
    
    return count;
}