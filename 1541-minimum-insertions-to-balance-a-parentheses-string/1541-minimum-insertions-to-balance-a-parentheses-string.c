int minInsertions(char* s) {
    int insertions = 0;
    int needed_right = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == '(') {
            if (needed_right % 2 != 0) {
                insertions++;
                needed_right--;
            }
            needed_right += 2;
        } else {
            needed_right--;
            if (needed_right < 0) {
                insertions++;
                needed_right += 2;
            }
        }
    }
    return insertions + needed_right;
}