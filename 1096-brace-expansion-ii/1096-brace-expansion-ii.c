typedef struct {
    char* key;
    UT_hash_handle hh;
} HashItem;

HashItem* hashFindItem(HashItem** obj, char* key) {
    HashItem* pEntry = NULL;
    HASH_FIND_STR(*obj, key, pEntry);
    return pEntry;
}

bool hashAddItem(HashItem** obj, char* key) {
    if (hashFindItem(obj, key)) {
        return false;
    }
    HashItem* pEntry = (HashItem*)malloc(sizeof(HashItem));
    pEntry->key = strdup(key);
    HASH_ADD_STR(*obj, key, pEntry);
    return true;
}

void hashFree(HashItem** obj) {
    HashItem *curr = NULL, *tmp = NULL;
    HASH_ITER(hh, *obj, curr, tmp) {
        HASH_DEL(*obj, curr);
        free(curr->key);
        free(curr);
    }
}

bool isLetter(char c) { return c >= 'a' && c <= 'z'; }

void setUnion(HashItem** dest, HashItem** src) {
    HashItem *curr = NULL, *tmp = NULL;
    HASH_ITER(hh, *src, curr, tmp) { hashAddItem(dest, curr->key); }
}

int cmpstr(const void* a, const void* b) {
    return strcmp(*(const char**)a, *(const char**)b);
}

char** braceExpansionII(char* expression, int* returnSize) {
    int len = strlen(expression);

    // Operator stack
    char* op = (char*)malloc((len + 1) * sizeof(char));
    int opLen = 0;

    // Set stack
    HashItem** stk = (HashItem**)malloc((len + 1) * sizeof(HashItem*));
    int stkLen = 0;

    for (int i = 0; i < len; i++) {
        if (expression[i] == ',') {
            // Keep popping operators from the top of the stack until the stack
            // is empty or its top is not a multiplication sign
            while (opLen > 0 && op[opLen - 1] == '*') {
                int l = stkLen - 2, r = stkLen - 1;

                // Cartesian product operation
                HashItem* tmp = NULL;
                HashItem *currLeft = NULL, *tmpLeft = NULL;
                HASH_ITER(hh, stk[l], currLeft, tmpLeft) {
                    HashItem *currRight = NULL, *tmpRight = NULL;
                    HASH_ITER(hh, stk[r], currRight, tmpRight) {
                        char* combined = (char*)malloc(
                            strlen(currLeft->key) + strlen(currRight->key) + 1);
                        strcpy(combined, currLeft->key);
                        strcat(combined, currRight->key);
                        hashAddItem(&tmp, combined);
                        free(combined);
                    }
                }

                hashFree(&stk[l]);
                stk[l] = tmp;
                hashFree(&stk[r]);
                stk[r] = NULL;
                opLen--;
                stkLen--;
            }
            op[opLen++] = '+';
        } else if (expression[i] == '{') {
            // First determine whether a multiplication sign needs to be added,
            // then push { onto the operator stack
            if (i > 0 &&
                (expression[i - 1] == '}' || isLetter(expression[i - 1]))) {
                op[opLen++] = '*';
            }
            op[opLen++] = '{';
        } else if (expression[i] == '}') {
            // Keep popping operators from the top of the stack until its top is
            // {
            while (opLen > 0 && op[opLen - 1] != '{') {
                int l = stkLen - 2, r = stkLen - 1;

                if (op[opLen - 1] == '+') {
                    // Union operation
                    setUnion(&stk[l], &stk[r]);
                } else {
                    // Cartesian product operation
                    HashItem* tmp = NULL;
                    HashItem *currLeft = NULL, *tmpLeft = NULL;
                    HASH_ITER(hh, stk[l], currLeft, tmpLeft) {
                        HashItem *currRight = NULL, *tmpRight = NULL;
                        HASH_ITER(hh, stk[r], currRight, tmpRight) {
                            char* combined =
                                (char*)malloc(strlen(currLeft->key) +
                                              strlen(currRight->key) + 1);
                            strcpy(combined, currLeft->key);
                            strcat(combined, currRight->key);
                            hashAddItem(&tmp, combined);
                            free(combined);
                        }
                    }

                    hashFree(&stk[l]);
                    stk[l] = tmp;
                }

                hashFree(&stk[r]);
                stk[r] = NULL;
                opLen--;
                stkLen--;
            }
            opLen--;  // Pop '{'
        } else {
            // First determine whether a multiplication sign needs to be added,
            // then push the newly constructed set onto the set stack
            if (i > 0 &&
                (expression[i - 1] == '}' || isLetter(expression[i - 1]))) {
                op[opLen++] = '*';
            }
            // Create a single-character set
            stk[stkLen] = NULL;
            char str[2] = {expression[i], '\0'};
            hashAddItem(&stk[stkLen], str);
            stkLen++;
        }
    }

    // Process the remaining operators
    while (opLen > 0) {
        int l = stkLen - 2, r = stkLen - 1;

        if (op[opLen - 1] == '+') {
            // Union operation
            setUnion(&stk[l], &stk[r]);
        } else {
            // Cartesian product operation
            HashItem* tmp = NULL;
            HashItem *currLeft = NULL, *tmpLeft = NULL;
            HASH_ITER(hh, stk[l], currLeft, tmpLeft) {
                HashItem *currRight = NULL, *tmpRight = NULL;
                HASH_ITER(hh, stk[r], currRight, tmpRight) {
                    char* combined = (char*)malloc(strlen(currLeft->key) +
                                                   strlen(currRight->key) + 1);
                    strcpy(combined, currLeft->key);
                    strcat(combined, currRight->key);
                    hashAddItem(&tmp, combined);
                    free(combined);
                }
            }

            hashFree(&stk[l]);
            stk[l] = tmp;
        }

        hashFree(&stk[r]);
        stk[r] = NULL;
        opLen--;
        stkLen--;
    }

    HashItem* resultSet = stk[0];
    int count = HASH_COUNT(resultSet);
    *returnSize = count;

    char** result = (char**)malloc(count * sizeof(char*));
    HashItem *curr = NULL, *tmp = NULL;
    int i = 0;
    HASH_ITER(hh, resultSet, curr, tmp) {
        result[i] = strdup(curr->key);
        i++;
    }

    qsort(result, count, sizeof(char*), cmpstr);
    hashFree(&resultSet);
    free(op);
    free(stk);

    return result;
}