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

#include <spdlog/logger.h>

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
        extern spdlog::logger* g_logger;
    }
}

#define CU_LOG_IMPL(level, ...) do { \
    if (CU::PrivateImplementation::g_logger && CU::PrivateImplementation::g_logger->should_log(level)) { \
        CU::PrivateImplementation::g_logger->log( \
            spdlog::source_loc{__FILE__, __LINE__, __func__}, level, __VA_ARGS__); \
    } \
} while (0)

#define CU_LOG_ERROR(...) CU_LOG_IMPL(spdlog::level::err, __VA_ARGS__)
#define CU_LOG_INFO(...)  CU_LOG_IMPL(spdlog::level::info, __VA_ARGS__)
#define CU_LOG_TRACE(...) CU_LOG_IMPL(spdlog::level::trace, __VA_ARGS__)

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
