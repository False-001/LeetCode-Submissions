#include <stdbool.h>

bool checkValidString(char* s) {
    int cmin = 0; // Minimum possible open parentheses
    int cmax = 0; // Maximum possible open parentheses
    
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == '(') {
            cmin++;
            cmax++;
        } else if (s[i] == ')') {
            cmin--;
            cmax--;
        } else if (s[i] == '*') {
            cmin--; // If treated as ')'
            cmax++; // If treated as '('
        }
        // If maximum possible open parentheses is negative, 
        // there are too many closing parentheses.
        if (cmax < 0) return false;
        // Minimum open parentheses cannot be negative
        if (cmin < 0) cmin = 0;
    }
    // Valid if we can achieve exactly 0 open parentheses
    return cmin == 0;
}