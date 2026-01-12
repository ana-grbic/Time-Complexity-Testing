// Code.h
#pragma once
#include <vector>
#include "TestConfig.h"
using namespace std;

int testFunction(const vector<int>& vec, int target);

class TestEnvironment {
public:
    inline static vector<int> input;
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

    static vector<int> generateInput(int size) {
        vector<int> vec(size);
        for (int i = 0; i < size; ++i)
            vec[i] = i + 1;
        target = size - 1;
        return vec;
    }
};