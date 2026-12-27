// Copyright (c) 2026, Yakov Usoltsev
// Email: yakovmen62@gmail.com
//
// License: MIT

#include <cu/log-utils.hpp>

#ifdef ENABLE_CU_LOG_UTILS

#include <cu/file-utils.hpp>

#include <quill/Backend.h>
#include <quill/Frontend.h>
#include <quill/backend/PatternFormatter.h>
#include <quill/sinks/ConsoleSink.h>
#include <quill/sinks/FileSink.h>

#include <algorithm>
#include <iostream>
#include <unordered_set>

namespace CU::PrivateImplementation {
    static quill::LogLevel to_quill_level(CULogLevel level) {
        switch (level) {
            case E_LOG_LEVEL_ERROR:
                return quill::LogLevel::Error;
            case E_LOG_LEVEL_INFO:
                return quill::LogLevel::Info;
            case E_LOG_LEVEL_TRACE:
                return quill::LogLevel::TraceL1;
            case E_LOG_LEVEL_OFF:
                return quill::LogLevel::None;
            default:
                return quill::LogLevel::None;
        }
    }

    static CULogConfig read_log_config(const std::filesystem::path& path) {
        if (std::filesystem::exists(path)) {
            CULogConfig config;
            std::string error;
            if (macrojson::E_MJSON_OK == macrojson::json_file_to_object(path, config, error)) {
                return config;
            }

            std::cerr << path << ": " << (error.empty() ? "Cannot read log configuration" : error) << '\n';
        }

#ifdef CU_LOG_OVERWRITE_DEFAULT_CONFIG
        return CU::get_default_log_config();
#else
        return {};
#endif
    }

    static std::optional<quill::PatternFormatterOptions> get_log_format(const CULoggerConfig& entry) {
        if (!entry.format || entry.format->empty()) {
            return std::nullopt;
        }

        quill::PatternFormatterOptions options{*entry.format};
        try {
            // Validate before Quill constructs the sink formatter on the backend thread.
            quill::PatternFormatter formatter{options};
        } catch (const quill::QuillError& error) {
            std::cerr << "Invalid log format for " << entry.output << ": " << error.what()
                      << "; using default format\n";
            return std::nullopt;
        }
        return options;
    }

    static quill::Logger* init_logger() try {
        auto config_path = get_current_module_path();
        config_path.replace_extension(".log.json");

        const auto config = read_log_config(config_path);

        std::unordered_set<std::string> outputs;
        std::vector<std::shared_ptr<quill::Sink>> sinks;
        auto level = quill::LogLevel::None;

        for (const auto& entry : config.loggers) {
            if (!outputs.insert(entry.output).second) {
                std::cerr << config_path << ": ignoring duplicate log output: " << entry.output << '\n';
                continue;
            }

            const auto threshold = to_quill_level(entry.level);
            if (threshold == quill::LogLevel::None) {
                continue;
            }

            std::shared_ptr<quill::Sink> sink;
            try {
                if (entry.output == "console") {
                    quill::ConsoleSinkConfig options;
                    options.set_override_pattern_formatter_options(get_log_format(entry));
                    sink = quill::Frontend::create_or_get_sink<quill::ConsoleSink>("common-utils-console", options);
                }
                else if (entry.output == "file") {
                    if (!entry.file_path || entry.file_path->empty()) {
                        std::cerr << "Missing file_path for file log output\n";
                        continue;
                    }
                    quill::FileSinkConfig options;
                    options.set_override_pattern_formatter_options(get_log_format(entry));
                    sink = quill::Frontend::create_or_get_sink<quill::FileSink>(
                        config_path.parent_path() / *entry.file_path, options);
                }
                else {
                    std::cerr << "Unsupported log output: " << entry.output << '\n';
                    continue;
                }
            } catch (const std::exception& error) {
                std::cerr << "Cannot initialize log output " << entry.output << ": " << error.what() << '\n';
                continue;
            }

            sink->set_log_level_filter(threshold);
            sinks.push_back(std::move(sink));
            level = std::min(level, threshold);
        }

        if (sinks.empty()) {
            return nullptr;
        }

        quill::Backend::start();
        auto* logger = quill::Frontend::create_or_get_logger("common-utils", std::move(sinks));
        logger->set_log_level(level);
        return logger;
    } catch (const std::exception& error) {
        std::cerr << "Cannot initialize logger: " << error.what() << '\n';
        return nullptr;
    }

    quill::Logger* g_logger = init_logger();
} // namespace CU::PrivateImplementation

#endif // ENABLE_CU_LOG_UTILS
