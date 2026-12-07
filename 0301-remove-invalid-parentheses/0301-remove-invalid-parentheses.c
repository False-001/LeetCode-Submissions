#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

void recurse(
    const char* s,
    int index,
    int leftCount,
    int rightCount,
    int leftRem,
    int rightRem,
    char* expression,
    int expr_len,
    char*** validExpressions,
    int* count,
    int* cap) {

    // If we reached the end of the string
    if (s[index] == '\0') {
        if (leftRem == 0 && rightRem == 0) {
            expression[expr_len] = '\0';
            
            // HashSet duplicate check simulation
            for (int i = 0; i < *count; i++) {
                if (strcmp((*validExpressions)[i], expression) == 0) {
                    return; // Already exists, do not add
                }
            }
            
            // Resize result array if it exceeds capacity
            if (*count >= *cap) {
                *cap *= 2;
                *validExpressions = (char**)realloc(*validExpressions, (*cap) * sizeof(char*));
            }
            (*validExpressions)[*count] = strdup(expression);
            (*count)++;
        }
    } else {
        char character = s[index];
        int length = expr_len;

        // The discard case. Note that here we have our pruning condition.
        if ((character == '(' && leftRem > 0) || (character == ')' && rightRem > 0)) {
            recurse(
                s,
                index + 1,
                leftCount,
                rightCount,
                leftRem - (character == '(' ? 1 : 0),
                rightRem - (character == ')' ? 1 : 0),
                expression,
                expr_len,
                validExpressions,
                count,
                cap);
        }

        // expression.append(character);
        expression[expr_len] = character;

        // Simply recurse one step further if the current character is not a parenthesis.
        if (character != '(' && character != ')') {
            recurse(s, index + 1, leftCount, rightCount, leftRem, rightRem, expression, expr_len + 1, validExpressions, count, cap);
        } else if (character == '(') {
            // Consider an opening bracket.
            recurse(s, index + 1, leftCount + 1, rightCount, leftRem, rightRem, expression, expr_len + 1, validExpressions, count, cap);
        } else if (rightCount < leftCount) {
            // Consider a closing bracket.
            recurse(s, index + 1, leftCount, rightCount + 1, leftRem, rightRem, expression, expr_len + 1, validExpressions, count, cap);
        }

        // Delete for backtracking (implicitly done in C by not preserving expr_len changes)
    }
}

char** removeInvalidParentheses(char* s, int* returnSize) {
    int left = 0, right = 0;
    int len = strlen(s);

    // First, we find out the number of misplaced left and right parentheses.
    for (int i = 0; i < len; i++) {
        if (s[i] == '(') {
            left++;
        } else if (s[i] == ')') {
            right = (left == 0) ? right + 1 : right;
            left = (left > 0) ? left - 1 : left;
        }
    }

    // Initialize list array values
    int count = 0;
    int cap = 16;
    char** validExpressions = (char**)malloc(cap * sizeof(char*));
    char* expression = (char*)malloc((len + 1) * sizeof(char));

    recurse(s, 0, 0, 0, left, right, expression, 0, &validExpressions, &count, &cap);

    free(expression);
    *returnSize = count;
    return validExpressions;
}