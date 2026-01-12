#include "Code.h"
#include "TestConfig.h"

int main() {
    TestConfig config = TestEnvironment::createTestConfig();
    config.runWithTimeout();
    config.runMultipleTests(100);
    return 0;
}