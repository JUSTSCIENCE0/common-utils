// Copyright (c) 2026, Yakov Usoltsev
// Email: yakovmen62@gmail.com
//
// License: MIT

#include <cu/log-utils.hpp>

#ifdef CU_LOG_OVERWRITE_DEFAULT_CONFIG
CULogConfig CU::get_default_log_config() {
    return {
        .loggers = {
            CULoggerConfig{
                .output = "console",
                .level = E_LOG_LEVEL_TRACE
            }
        }
    };
}
#endif

int main() {
    LOGI("Logger started");
    LOGE("Request {} failed: {}", 42, "timeout");

    int evaluations = 0;
    LOGT("Trace argument: {}", ++evaluations);
    LOGI("Trace arguments evaluated: {}", evaluations);
    return 0;
}
