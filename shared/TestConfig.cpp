// TestConfig.cpp
#include "TestConfig.h"
#include "Code.h" 
#include <iostream>
#include <cmath>
#include <numeric>
#include <chrono>
#include <functional>
#include <map>
#include <algorithm>
#include <thread>
#include <atomic>
#include <cstdlib>
using namespace std;
using namespace std::chrono;

TestConfig::TestConfig(bool printOutput, ComplexityType expectedComplexity)
    : printAllOutput(printOutput),
      expectedComplexity(expectedComplexity) {}

vector<int> TestConfig::generateInputSizes() const {
    switch (expectedComplexity) {
        case ComplexityType::Constant:      return {10000, 100000, 1000000};
        case ComplexityType::Logarithmic:   return {10000, 100000, 1000000};
        case ComplexityType::Linear:        return {100, 1000, 10000};
        case ComplexityType::Linearithmic:  return {100, 1000, 10000};
        case ComplexityType::Quadratic:     return {100, 300, 600};
        case ComplexityType::Exponential:   return {4, 6, 8};
        default:                            return {100, 500, 1000};
    }
}

int TestConfig::setOptimalNumRuns() const {
    switch (expectedComplexity) {
        case ComplexityType::Constant:      return 100;
        case ComplexityType::Logarithmic:   return 100;
        case ComplexityType::Linear:        return 100;
        case ComplexityType::Linearithmic:  return 10;
        case ComplexityType::Quadratic:     return 10;
        case ComplexityType::Exponential:   return 10;
        default:                            return 10;
    }
}

string toString(ComplexityType type) {
    switch (type) {
        case ComplexityType::Constant:      return "O(1)";
        case ComplexityType::Logarithmic:   return "O(log n)";
        case ComplexityType::Linear:        return "O(n)";
        case ComplexityType::Linearithmic:  return "O(n log n)";
        case ComplexityType::Quadratic:     return "O(n^2)";
        case ComplexityType::Exponential:   return "O(2^n)";
        default:                            return "Unknown";
    }
}

void TestConfig::runSingleTest(int size, int numRuns) {
    TestEnvironment::input = TestEnvironment::generateInput(size);

    if (printAllOutput) {
        cout << "\nTesting " << toString(expectedComplexity) << " with " << size << " elements...\n";
    }

    auto start = high_resolution_clock::now();
    for (int i = 0; i < numRuns; ++i) {
        TestEnvironment::runTestCode();
    }
    auto end = high_resolution_clock::now();
    long long time = (expectedComplexity == ComplexityType::Logarithmic) ?
        duration_cast<nanoseconds>(end - start).count() :
        duration_cast<microseconds>(end - start).count();

    if (printAllOutput) {
        string symbol = (expectedComplexity == ComplexityType::Logarithmic) ? "ns" : "µs";
        cout << "Time: " << time << symbol << "\n";
    }

    results.push_back({size, expectedComplexity, time});
}

ComplexityType TestConfig::calculateComplexity() const {
    vector<int> inputs;
    vector<long long> times;
    for (const auto& r : results) {
        inputs.push_back(r.inputSize);
        times.push_back(r.avgTime);
    }

    map<ComplexityType, function<double(int)>> models = {
        {ComplexityType::Constant,     [](int n) { return 1.0; }},
        {ComplexityType::Logarithmic,  [](int n) { return log2(n); }},
        {ComplexityType::Linear,       [](int n) { return static_cast<double>(n); }},
        {ComplexityType::Linearithmic, [](int n) { return n * log2(n); }},
        {ComplexityType::Quadratic,    [](int n) { return static_cast<double>(n * n); }},
        {ComplexityType::Exponential,  [](int n) { return pow(2.0, n); }}
    };

    vector<double> actualRatios;
    for (size_t i = 1; i < times.size(); ++i)
        if (times[i - 1] != 0)
            actualRatios.push_back(static_cast<double>(times[i]) / times[i - 1]);

    vector<pair<ComplexityType, double>> scores;

    for (const auto& [name, model] : models) {
        vector<double> expectedRatios;
        for (size_t i = 1; i < inputs.size(); ++i) {
            double prev = model(inputs[i - 1]);
            double curr = model(inputs[i]);
            expectedRatios.push_back((prev == 0) ? 1.0 : curr / prev);
        }

        vector<double> diffs;
        for (size_t i = 0; i < actualRatios.size(); ++i)
            if (expectedRatios[i] != 0)
                diffs.push_back(abs(actualRatios[i] / expectedRatios[i] - 1.0));

        double avgDiff = diffs.empty() ? INFINITY :
                         accumulate(diffs.begin(), diffs.end(), 0.0) / diffs.size();

        scores.emplace_back(name, avgDiff);
    }

    sort(scores.begin(), scores.end(), [](auto& a, auto& b) {
        return a.second < b.second;
    });
    
    ComplexityType estimated = scores.front().first;

    if (printAllOutput) {
        cout << "\nExpected Time Complexity:  " << toString(expectedComplexity) << "\n";
        cout << "Estimated Time Complexity: " << toString(estimated) << "\n";
    }

    return estimated;
}

int TestConfig::runMultipleTests(int totalRuns) {
    int matchCount = 0;
    int mismatchCount = 0;

    int numRuns = setOptimalNumRuns();
    vector<ComplexityType> earlyEstimates;

    for (int run = 1; run <= totalRuns; ++run) {
        results.clear();

        if (printAllOutput)
            cout << "\nTest " << run << ":\n";

        for (int size : sizes) {
            runSingleTest(size, numRuns);
        }

        ComplexityType estimated = calculateComplexity();
        earlyEstimates.push_back(estimated);

        if (estimated == expectedComplexity) {
            ++matchCount;
            if (printAllOutput)
                cout << "Match.\n";
        } else {
            ++mismatchCount;
            if (printAllOutput)
                cout << "Mismatch (Estimated: " << toString(estimated) << ")\n";
        }
        if (run == 10 && mismatchCount >= 8) {
            map<ComplexityType, int> freq;
            for (ComplexityType type : earlyEstimates)
                ++freq[type];

                ComplexityType newExpected;
                int maxCount = -1;

                for (const auto& pair : freq) {
                    if (pair.second > maxCount) {
                        maxCount = pair.second;
                        newExpected = pair.first;
                    }
                }

            cout << "\n[WARNING] Only " << (run - mismatchCount) << " of the first 10 runs matched the expected complexity ("
                 << toString(expectedComplexity) << ").\n";
            cout << "The code appears to behave more like: " << toString(newExpected) << ".\n";
            cout << "Restarting test with new expected complexity: " << toString(newExpected) << "\n\n";

            expectedComplexity = newExpected;
            sizes = generateInputSizes();
            runMultipleTests(100);
            return 0;
        }
    }

    cout << "\nFinal Results: " << matchCount << " / " << totalRuns
         << " runs matched the expected complexity " << toString(expectedComplexity) << ".\n";
    cout << matchCount << "% chance that the code is " << toString(expectedComplexity) << ".\n";
    return matchCount;
}

void TestConfig::runWithTimeout() {
    auto runOrFail = [&](int inputSize, int microseconds) {
        TestEnvironment::input = TestEnvironment::generateInput(inputSize);
        atomic<bool> finished{false};

        thread([&]() {
            TestEnvironment::runTestCode();
            finished = true;
        }).detach();

        this_thread::sleep_for(chrono::microseconds(microseconds));
        if (!finished) {
            cerr << "Error: Test timed out. The selected expected time complexity may be too optimistic, or the function has significant constant-time overhead.\n"
                 << "Try selecting a higher expected time complexity or reducing constant overhead.\n";
            exit(EXIT_FAILURE);
        }
    };

    sizes = generateInputSizes();
    switch (expectedComplexity) {
        case ComplexityType::Constant:
        case ComplexityType::Logarithmic:
        case ComplexityType::Linear:
            runOrFail(10000, 500);
            break;
        case ComplexityType::Linearithmic:
            runOrFail(10000, 3000);
            break;
        case ComplexityType::Quadratic:
            runOrFail(sizes[2], 3000);
            break;
        case ComplexityType::Exponential:
        default:
            runOrFail(sizes[2], 100000);
            break;
    }
}