// Code.cpp
#include "Code.h"
using namespace std;

int testFunction(ListNode* head, int target) {
    while (head) {
        if (head->val == target) break;
        head = head->next;
    }
    return 0;
}