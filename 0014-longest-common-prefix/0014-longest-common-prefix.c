char* longestCommonPrefix(char** strs, int strsSize) {
    // If the array is empty, return an empty string
    if (strsSize == 0) {
        return "";
    }
    
    // Scan vertically through each character index of the first string
    for (int i = 0; strs[0][i] != '\0'; i++) {
        char current_char = strs[0][i];
        
        // Compare current_char with the same position in all other strings
        for (int j = 1; j < strsSize; j++) {
            // Mismatch found if string j is shorter or has a different character
            if (strs[j][i] == '\0' || strs[j][i] != current_char) {
                // Truncate the first string here and return it as the prefix
                strs[0][i] = '\0';
                return strs[0];
            }
        }
    }
    
    // If no mismatch is found, the entire first string is the common prefix
    return strs[0];
}