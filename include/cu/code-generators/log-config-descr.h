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
        "Quill log line pattern, e.g. %(time) [%(log_level)] %(message)")
    MJSON_FIELD(std::optional<std::string>, file_path, "File Path",
        "Path with %(exe) (module name without extension), %(date) (YYYY-MM-DD), %(time) (HH-MM-SS), %(pid) at logger startup")
    MJSON_FIELD(std::optional<std::vector<CULogCustomOption>>, custom_options,
        "Custom Options", "Options for a custom output")
MJSON_OBJECT_END(CULoggerConfig)

MJSON_OBJECT_BEGIN(CULogConfig, "Logging Configuration", nullptr)
    MJSON_FIELD(std::vector<CULoggerConfig>, loggers, "Loggers", "List of logger configurations")
MJSON_OBJECT_END(CULogConfig)

