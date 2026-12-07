#include <string.h>
#include <stdlib.h>

char* removeOuterParentheses(char* s) {
    int len = strlen(s);
    // Allocate memory for the result string (same max length as s + null terminator)
    char* result = (char*)malloc((len + 1) * sizeof(char));
    
    int writeIdx = 0;
    int opened = 0; // Tracks the depth of nested parentheses
    
    for (int i = 0; i < len; i++) {
        if (s[i] == '(') {
            // If it's not the outermost opening parenthesis, add it to result
            if (opened > 0) {
                result[writeIdx++] = s[i];
            }
            opened++;
        } else if (s[i] == ')') {
            opened--;
            // If it's not the outermost closing parenthesis, add it to result
            if (opened > 0) {
                result[writeIdx++] = s[i];
            }
        }
    }
    
    // Null-terminate the string
    result[writeIdx] = '\0';
    
    return result;
}