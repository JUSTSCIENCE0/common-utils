// Copyright (c) 2026, Yakov Usoltsev
// Email: yakovmen62@gmail.com
//
// License: MIT

#include <cu/log-utils.hpp>
#include <cu/file-utils.hpp>
#include <chrono>
#include <string_view>
#include <thread>

extern "C"
#ifdef _WIN32
__declspec(dllimport)
#endif
int log_sample(int cycle);

class Plugin {
public:
    explicit Plugin(const char* name) :
            m_name(name) {
        const auto path = CU::get_current_module_path().parent_path() / name;
        std::cerr << "Loading " << name << std::endl;
#ifdef _WIN32
        m_module = LoadLibraryW(path.c_str());
        if (m_module) {
            shutdown = reinterpret_cast<ShutdownFunc>(GetProcAddress(m_module, "plugin_shutdown"));
            if (!shutdown) {
                std::cerr << "Cannot resolve plugin_shutdown: " << GetLastError() << '\n';
                return;
            }
            log_sample = reinterpret_cast<LogSampleFunc>(GetProcAddress(m_module, "log_sample"));
        }
        if (!log_sample) {
            std::cerr << "Cannot load " << name << ": " << GetLastError() << '\n';
        }
#else
        m_module = dlopen(path.c_str(), RTLD_NOW | RTLD_LOCAL);
        if (m_module) {
            dlerror();
            log_sample = reinterpret_cast<LogSampleFunc>(dlsym(m_module, "log_sample"));
        }
        if (const char* error = dlerror()) {
            std::cerr << "Cannot load " << name << ": " << error << '\n';
            log_sample = nullptr;
        }
#endif
    }

    Plugin(const Plugin&) = delete;
    Plugin& operator=(const Plugin&) = delete;

    ~Plugin() {
        if (m_module) {
            std::cerr << "Unloading " << m_name << std::endl;
#ifdef _WIN32
            if (shutdown)
                shutdown();
            if (!FreeLibrary(m_module)) {
                std::cerr << "FreeLibrary failed: " << GetLastError() << '\n';
            }
#else
            if (dlclose(m_module) != 0) {
                std::cerr << "dlclose failed: " << dlerror() << '\n';
            }
#endif
        }
    }

    static bool is_loaded(const char* name) {
        const auto path = CU::get_current_module_path().parent_path() / name;
#ifdef _WIN32
        return GetModuleHandleW(path.c_str()) != nullptr;
#else
        void* handle = dlopen(path.c_str(), RTLD_NOW | RTLD_NOLOAD);
        if (!handle) return false;
        dlclose(handle);
        return true;
#endif
    }

    using LogSampleFunc = int (*)(int);
    LogSampleFunc log_sample = nullptr;

private:
    const char* m_name;
#ifdef _WIN32
    using ShutdownFunc = void (*)() noexcept;
    ShutdownFunc shutdown = nullptr;
    HMODULE m_module;
#else
    void* m_module;
#endif
};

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

int main(int argc, char** argv) {
    LOGI("Logger started");
    LOGE("Request {} failed: {}", 42, "timeout");

    int evaluations = 0;
    LOGT("Trace argument: {}", ++evaluations);
    LOGI("Trace arguments evaluated: {}", evaluations);

    if (argc == 2 && std::string_view(argv[1]) == "--plugins") {
        for (int cycle = 1; cycle <= 2; ++cycle) {
            bool levels_match;
            {
                Plugin a(PLUGIN_A);
                if (!a.log_sample) return 1;
                const int trace_a = a.log_sample(cycle);
                const int trace_b = log_sample(cycle);
                LOGE("Host cycle {}: trace evaluations A={}, B={}", cycle, trace_a, trace_b);
                levels_match = trace_a == 1 && trace_b == 0;
            }
            const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
            while (Plugin::is_loaded(PLUGIN_A)) {
                if (std::chrono::steady_clock::now() >= deadline) {
                    std::cerr << PLUGIN_A << " still loaded after cycle " << cycle << '\n';
                    LOGE("Host after plugin unload attempt");
                    return 3;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
            if (!levels_match) return 2;
        }
        LOGE("Host after plugin unload");
    }
    return 0;
}
