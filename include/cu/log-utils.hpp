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

#ifndef QUILL_DISABLE_NON_PREFIXED_MACROS
#  define QUILL_DISABLE_NON_PREFIXED_MACROS
#endif
#include <quill/LogMacros.h>
#include <quill/Logger.h>

namespace CU::PrivateImplementation {
    extern quill::Logger* g_logger;
}

#define CU_LOG_IMPL(log_macro, ...) do { \
    if (CU::PrivateImplementation::g_logger) { \
        log_macro(CU::PrivateImplementation::g_logger, __VA_ARGS__); \
    } \
} while (0)

#define CU_LOG_ERROR(...) CU_LOG_IMPL(QUILL_LOG_ERROR, __VA_ARGS__)
#define CU_LOG_INFO(...)  CU_LOG_IMPL(QUILL_LOG_INFO, __VA_ARGS__)
#define CU_LOG_TRACE(...) CU_LOG_IMPL(QUILL_LOG_TRACE_L1, __VA_ARGS__)

#else

#define CU_LOG_ERROR(...)
#define CU_LOG_INFO(...)
#define CU_LOG_TRACE(...)

#endif // ENABLE_CU_LOG_UTILS

#if !defined(CU_LOG_DISABLE_SHORT_MACROS)
#  define LOGE(...) CU_LOG_ERROR(__VA_ARGS__)
#  define LOGI(...) CU_LOG_INFO(__VA_ARGS__)
#  define LOGT(...) CU_LOG_TRACE(__VA_ARGS__)
#endif
