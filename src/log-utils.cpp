// Copyright (c) 2026, Yakov Usoltsev
// Email: yakovmen62@gmail.com
//
// License: MIT

#include <cu/log-utils.hpp>

#ifdef ENABLE_CU_LOG_UTILS

#include <quill/Backend.h>
#include <quill/Frontend.h>
#include <quill/sinks/ConsoleSink.h>

namespace CU::PrivateImplementation {
    quill::Logger* g_logger = [] {
        quill::Backend::start();
        auto sink = quill::Frontend::create_or_get_sink<quill::ConsoleSink>("common-utils-console");
        return quill::Frontend::create_or_get_logger("common-utils", sink);
    }();
} // namespace CU::PrivateImplementation

#endif // ENABLE_CU_LOG_UTILS
