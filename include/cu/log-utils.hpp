// Copyright (c) 2026, Yakov Usoltsev
// Email: yakovmen62@gmail.com
//
// License: MIT

#pragma once

#ifdef ENABLE_CU_LOG_UTILS

#include <cu/log-config.hpp>

#ifdef CU_LOG_OVERWRITE_DEFAULT_CONFIG
namespace CU {
    // Define once in the application. Called during logger initialization if no valid config is available.
    CULogConfig get_default_log_config();
}
#endif

#include <atomic>
#include <format>
#include <source_location>
#include <string_view>

namespace CU {
    // Drains queued messages and permanently stops logging in this module.
    // On Windows, the MSVC runtime can keep a DLL loaded while its logging
    // thread is running. For a dynamically unloaded DLL, call this from
    // inside the DLL after all logging clients have stopped and before
    // the host calls FreeLibrary. Never call it from DllMain.
    // Otherwise, explicit shutdown is normally unnecessary: executables
    // and modules with normal static destruction clean up automatically.
    void shutdown_logger() noexcept;

    namespace PrivateImplementation {
        extern std::atomic<CULogLevel> g_log_level;

        static inline bool should_log(CULogLevel level) noexcept {
            return level <= g_log_level.load(std::memory_order_relaxed);
        }

        void log_impl(CULogLevel level, const std::source_location& location,
                      std::string_view format, std::format_args args);

        void log(CULogLevel level, const std::source_location& location, std::string_view message);
        template<typename... Args>
            requires (sizeof...(Args) > 0)
        inline void log(CULogLevel level, const std::source_location& location,
                        std::format_string<Args...> format, Args&&... args) {
            log_impl(level, location, format.get(), std::make_format_args(args...));
        }
    }
}

#define CU_LOG_IMPL(level, ...) do { \
    if (CU::PrivateImplementation::should_log(level)) { \
        CU::PrivateImplementation::log(level, std::source_location::current(), __VA_ARGS__); \
    } \
} while (0)

#define CU_LOG_ERROR(...) CU_LOG_IMPL(E_LOG_LEVEL_ERROR, __VA_ARGS__)
#define CU_LOG_INFO(...)  CU_LOG_IMPL(E_LOG_LEVEL_INFO, __VA_ARGS__)
#define CU_LOG_TRACE(...) CU_LOG_IMPL(E_LOG_LEVEL_TRACE, __VA_ARGS__)

#else

namespace CU {
    inline void shutdown_logger() noexcept {}
}

#define CU_LOG_ERROR(...)
#define CU_LOG_INFO(...)
#define CU_LOG_TRACE(...)

#endif // ENABLE_CU_LOG_UTILS

#if !defined(CU_LOG_DISABLE_SHORT_MACROS)
#  define LOGE(...) CU_LOG_ERROR(__VA_ARGS__)
#  define LOGI(...) CU_LOG_INFO(__VA_ARGS__)
#  define LOGT(...) CU_LOG_TRACE(__VA_ARGS__)
#endif
