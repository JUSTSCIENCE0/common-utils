// Copyright (c) 2026, Yakov Usoltsev
// Email: yakovmen62@gmail.com
//
// License: MIT

#include <cu/log-utils.hpp>

int main() {
    LOGI("Logger started");
    LOGE("Request {} failed: {}", 42, "timeout");

    // The default Info level must skip evaluation of trace arguments.
    int evaluations = 0;
    LOGT("Trace argument: {}", ++evaluations);
    return evaluations;
}
