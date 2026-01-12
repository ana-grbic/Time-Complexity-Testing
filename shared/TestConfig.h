// TestConfig.h
#pragma once
#include <string>
#include <vector>
#include <functional>
using namespace std;

enum class ComplexityType {
    Constant,
    Logarithmic,
    Linear,
    Linearithmic,
    Quadratic,
    Exponential,
    Unknown
};

class TestResult {
public:
    int inputSize;
    ComplexityType functionType;
    long long avgTime;
};

class TestConfig {
public:
    TestConfig(bool printOutput = false, ComplexityType expectedComplexity = ComplexityType::Unknown);

    void printResults() const;
    ComplexityType calculateComplexity() const;
    int runMultipleTests(int totalRuns);
    void runWithTimeout();

    bool printAllOutput;
    ComplexityType expectedComplexity;
    vector<int> sizes;

private:
    void runSingleTest(int size, int numRuns);
    vector<int> generateInputSizes() const;
    int setOptimalNumRuns() const;

    vector<TestResult> results;
};