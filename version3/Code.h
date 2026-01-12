// Code.h
#pragma once
#include "TestConfig.h"
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v) : val(v), next(nullptr) {}
};

int testFunction(ListNode* head, int target);

class TestEnvironment {
public:
    inline static ListNode* input;
    inline static int target;

    static void runTestCode() {
        testFunction(input, target);
    }

    static TestConfig createTestConfig() {
        return TestConfig(
            false,                         // printAllOutput
            ComplexityType::Linear    // expectedComplexity
        );
    }

    static ListNode* generateInput(int size) {
        target = size - 1;
        ListNode* head = new ListNode(0);
        ListNode* current = head;
        for (int i = 1; i < size; ++i) {
            current->next = new ListNode(i);
            current = current->next;
        }
        return head;
    }
};