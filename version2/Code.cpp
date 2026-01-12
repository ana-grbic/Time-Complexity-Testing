// Code.cpp
#include "Code.h"
using namespace std;

int testFunction(TreeNode* root, int target) {
    while (root) {
        if (root->val == target) break;
        else if (target < root->val) root = root->left;
        else root = root->right;
    }
    return 0;
}