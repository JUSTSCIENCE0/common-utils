#include <cu/log-utils.hpp>

#ifdef CU_LOG_OVERWRITE_DEFAULT_CONFIG
CULogConfig CU::get_default_log_config() {
    return {.loggers = {{.output = "console", .level = E_LOG_LEVEL_INFO}}};
}
#endif

#ifdef _WIN32
#  define PLUGIN_EXPORT __declspec(dllexport)
#else
#  define PLUGIN_EXPORT __attribute__((visibility("default")))
#endif

#ifdef LOG_DEMO_DYNAMIC_PLUGIN
extern "C" PLUGIN_EXPORT void plugin_shutdown() noexcept {
    CU::shutdown_logger();
}
#endif

extern "C" PLUGIN_EXPORT int log_sample(int cycle) {
    int evaluations = 0;
    LOGT("{} cycle {} trace {}", PLUGIN_NAME, cycle, ++evaluations);
    LOGI("{} cycle {} info", PLUGIN_NAME, cycle);
    LOGE("{} cycle {} error; trace evaluations: {}", PLUGIN_NAME, cycle, evaluations);
    return evaluations;
}
