// Copyright (c) 2026, Yakov Usoltsev
// Email: yakovmen62@gmail.com
//
// License: MIT

#ifdef ENABLE_CU_LOG_UTILS

#define CU_LOG_ERROR(format, ...)
#define CU_LOG_INFO(format, ...)
#define CU_LOG_TRACE(format, ...)

#if !defined(CU_LOG_DISABLE_SHORT_MACROS)
#  define LOGE(format, ...) CU_LOG_ERROR(format, ##__VA_ARGS__)
#  define LOGI(format, ...) CU_LOG_INFO(format, ##__VA_ARGS__)
#  define LOGT(format, ...) CU_LOG_TRACE(format, ##__VA_ARGS__)
#endif

#endif // ENABLE_CU_LOG_UTILS