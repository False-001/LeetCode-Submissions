#include <stdio.h>
#include <stdlib.h>

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */

// Structure to return both sum and count from the helper function
struct SubtreeInfo {
    int sum;
    int count;
};

struct SubtreeInfo calculateSubtree(struct TreeNode* node, int* matchCount) {
    // Base case: An empty node contributes 0 to both sum and count
    if (node == NULL) {
        struct SubtreeInfo empty = {0, 0};
        return empty;
    }
    
    // Recursively get info from left and right subtrees
    struct SubtreeInfo leftInfo = calculateSubtree(node->left, matchCount);
    struct SubtreeInfo rightInfo = calculateSubtree(node->right, matchCount);
    
    // Calculate current node's subtree sum and count
    int currentSum = leftInfo.sum + rightInfo.sum + node->val;
    int currentCount = leftInfo.count + rightInfo.count + 1;
    
    // In C, integer division automatically rounds down towards zero
    int average = currentSum / currentCount;
    
    // Check if the node's value equals the subtree average
    if (node->val == average) {
        (*matchCount)++;
    }
    
    // Return the accumulated info to the parent node
    struct SubtreeInfo currentInfo = {currentSum, currentCount};
    return currentInfo;
}

int averageOfSubtree(struct TreeNode* root) {
    int matchCount = 0;
    calculateSubtree(root, &matchCount);
    return matchCount;
}
