int scoreOfParentheses(char* s) {
    int score = 0;
    int depth = 0;
    
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == '(') {
            depth++;
        } else {
            depth--;
            // Check if this ')' forms an immediate '()' pair
            if (s[i - 1] == '(') {
                score += 1 << depth; // 1 << depth is equivalent to 2^depth
            }
        }
    }
    
    return score;
}