// Code.h
#pragma once
#include "TestConfig.h"
using namespace std;

struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;
        TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
    };

int testFunction(TreeNode* root, int target);

class TestEnvironment {
public:
    inline static TreeNode* input;
    inline static int target;

    static void runTestCode() {
        testFunction(input, target);
    }

    static TestConfig createTestConfig() {
        return TestConfig(
            false,                         // printAllOutput
            ComplexityType::Logarithmic    // expectedComplexity
        );
    }

    static TreeNode* buildBalancedBST(int start, int end) {
        if (start > end) return nullptr;
        int mid = start + (end - start) / 2;
        TreeNode* node = new TreeNode(mid);
        node->left = buildBalancedBST(start, mid - 1);
        node->right = buildBalancedBST(mid + 1, end);
        return node;
    }

    static TreeNode* generateInput(int size) {
        target = size - 1;
        return buildBalancedBST(0, size - 1);
    }
};