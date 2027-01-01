// Copyright (c) 2026, Yakov Usoltsev
// Email: yakovmen62@gmail.com
//
// License: MIT

MJSON_ENUM_BEGIN(CULogLevel, "Log Level", "Minimum log level")
    MJSON_ENUM_UNIT(E_LOG_LEVEL_OFF,   off)
    MJSON_ENUM_UNIT(E_LOG_LEVEL_ERROR, error)
    MJSON_ENUM_UNIT(E_LOG_LEVEL_INFO,  info)
    MJSON_ENUM_UNIT(E_LOG_LEVEL_TRACE, trace)
MJSON_ENUM_END(CULogLevel)

MJSON_OBJECT_BEGIN(CULogCustomOption, "Custom Output Option", nullptr)
    MJSON_FIELD(std::string, name, "Name", "Option name")
    MJSON_FIELD(std::string, value, "Value", "Option value")
MJSON_OBJECT_END(CULogCustomOption)

MJSON_OBJECT_BEGIN(CULoggerConfig, "Logger Configuration", nullptr)
    MJSON_FIELD(std::string, output, "Output", "Console, file, or custom output name")
    MJSON_FIELD(CULogLevel, level, "Level", "Minimum log level")
    MJSON_FIELD(std::optional<std::string>, format, "Format",
        "Log line pattern, e.g. %(time) [%(log_level)] %(short_source_location) %(message)\n"
        "%(time) - local time (HH:MM:SS.nnnnnnnnn)\n"
        "%(log_level) - log level name\n"
        "%(log_level_short_code) - single-letter log level\n"
        "%(message) - formatted message text\n"
        "%(thread_id) - ID of the thread that logged the message\n"
        "%(process_id) - process ID\n"
        "%(logger) - logger name\n"
        "%(file_name) - source file name without directories\n"
        "%(full_path) - source file path as supplied by the compiler\n"
        "%(line_number) - source line number\n"
        "%(function_name) - calling function name\n"
        "%(short_source_location) - source file name and line (file:line)\n"
        "%(source_location) - source file path and line (path:line)\n"
        "%% - literal percent sign")
    MJSON_FIELD(std::optional<std::string>, file_path, "File Path",
        "Log file path, relative to the module directory unless absolute. Expanded at logger startup:\n"
        "%(exe) - module name without extension\n"
        "%(date) - local date (YYYY-MM-DD)\n"
        "%(time) - local time (HH-MM-SS)\n"
        "%(pid) or %(process_id) - process ID")
    MJSON_FIELD(std::optional<std::vector<CULogCustomOption>>, custom_options,
        "Custom Options", "Options for a custom output")
MJSON_OBJECT_END(CULoggerConfig)

MJSON_OBJECT_BEGIN(CULogConfig, "Logging Configuration", nullptr)
    MJSON_FIELD(std::vector<CULoggerConfig>, loggers, "Loggers", "List of logger configurations")
MJSON_OBJECT_END(CULogConfig)

