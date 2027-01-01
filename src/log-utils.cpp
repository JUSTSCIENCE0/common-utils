// Copyright (c) 2026, Yakov Usoltsev
// Email: yakovmen62@gmail.com
//
// License: MIT

#include <cu/log-utils.hpp>

#ifdef ENABLE_CU_LOG_UTILS

#include <cu/file-utils.hpp>

#include <spdlog/async_logger.h>
#include <spdlog/details/thread_pool.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_sinks.h>

#include <algorithm>
#include <ctime>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string_view>
#include <unordered_set>

namespace CU::PrivateImplementation {
    static spdlog::level::level_enum to_spdlog_level(CULogLevel level) {
        switch (level) {
            case E_LOG_LEVEL_ERROR:
                return spdlog::level::err;
            case E_LOG_LEVEL_INFO:
                return spdlog::level::info;
            case E_LOG_LEVEL_TRACE:
                return spdlog::level::trace;
            case E_LOG_LEVEL_OFF:
            default:
                return spdlog::level::off;
        }
    }

    static CULogConfig read_log_config(const std::filesystem::path& path) {
        if (std::filesystem::exists(path)) {
            CULogConfig config;
            std::string error;
            if (macrojson::E_MJSON_OK == macrojson::json_file_to_object(path, config, error))
                return config;

            std::cerr << path << ": " << (error.empty() ? "Cannot read log configuration" : error) << '\n';
        }

#ifdef CU_LOG_OVERWRITE_DEFAULT_CONFIG
        return CU::get_default_log_config();
#else
        return {};
#endif
    }

    static std::string log_pattern(std::string_view format) {
        static constexpr std::pair<std::string_view, std::string_view> FIELDS[] = {
            { "%(time)", "%H:%M:%S.%F" },
            { "%(log_level)", "%l" },
            { "%(log_level_short_code)", "%L" },
            { "%(message)", "%v" },
            { "%(thread_id)", "%t" },
            { "%(process_id)", "%P" },
            { "%(logger)", "%n" },
            { "%(file_name)", "%s" },
            { "%(full_path)", "%g" },
            { "%(line_number)", "%#" },
            { "%(function_name)", "%!" },
            { "%(short_source_location)", "%s:%#" },
            { "%(source_location)", "%g:%#" }
        };

        std::string pattern;
        pattern.reserve(format.size());

        while (!format.empty()) {
            const auto pos = format.find('%');
            pattern.append(format.substr(0, pos));
            if (pos == std::string_view::npos)
                break;
            format.remove_prefix(pos);

            if (format.starts_with("%%")) {
                pattern += "%%";
                format.remove_prefix(2);
                continue;
            }

            if (format.starts_with("%(")) {
                const auto field = std::ranges::find_if(FIELDS, [&](const auto& item) {
                    return format.starts_with(item.first);
                });
                if (field == std::end(FIELDS)) {
                    std::cerr << "Invalid log format: " << format << "; using default format\n";
                    return "%+";
                }
                pattern += field->second;
                format.remove_prefix(field->first.size());
                continue;
            }

            pattern += '%';
            format.remove_prefix(1);
        }
        return pattern;
    }

    static inline std::filesystem::path expand_log_path(
            std::string_view pattern, const std::filesystem::path& module_name) {
        if (pattern.find("%(") == std::string_view::npos)
            return pattern;

        const auto now = std::time(nullptr);
        std::tm local{};
#ifdef _WIN32
        const auto pid = GetCurrentProcessId();
        if (localtime_s(&local, &now) != 0) {
#else
        const auto pid = getpid();
        if (!localtime_r(&now, &local)) {
#endif
            throw std::runtime_error("Cannot determine local time");
        }

        char date[11], time[9];
        if (!std::strftime(date, sizeof(date), "%Y-%m-%d", &local) ||
            !std::strftime(time, sizeof(time), "%H-%M-%S", &local))
            throw std::runtime_error("Cannot format log timestamp");

        std::filesystem::path result;
        while (!pattern.empty()) {
            const auto pos = pattern.find("%(");
            result += pattern.substr(0, pos);
            if (pos == std::string_view::npos)
                break;
            pattern.remove_prefix(pos);
            const auto end = pattern.find(')');
            if (end == std::string_view::npos) {
                result += pattern;
                break;
            }
            const auto token = pattern.substr(0, end + 1);
            if (token == "%(exe)")
                result += module_name;
            else if (token == "%(date)")
                result += date;
            else if (token == "%(time)")
                result += time;
            else if (token == "%(pid)" || token == "%(process_id)")
                result += std::to_string(pid);
            else
                result += token;
            pattern.remove_prefix(token.size());
        }
        return result;
    }

    struct LogBackend {
        std::shared_ptr<spdlog::details::thread_pool> pool;
        std::shared_ptr<spdlog::async_logger> logger;
        CULogLevel level = E_LOG_LEVEL_OFF;
    };

    static LogBackend init_logger() try {
        auto config_path = get_current_module_path();
        const auto module_name = config_path.stem();
        config_path.replace_extension(".log.json");

        const auto config = read_log_config(config_path);

        std::unordered_set<std::string> outputs;
        std::vector<spdlog::sink_ptr> sinks;
        auto level = E_LOG_LEVEL_OFF;

        for (const auto& entry : config.loggers) {
            if (!outputs.insert(entry.output).second) {
                std::cerr << config_path << ": ignoring duplicate log output: " << entry.output << '\n';
                continue;
            }

            const auto threshold = to_spdlog_level(entry.level);
            if (threshold == spdlog::level::off)
                continue;

            spdlog::sink_ptr sink;
            try {
                if (entry.output == "console")
                    sink = std::make_shared<spdlog::sinks::stdout_sink_mt>();
                else if (entry.output == "file") {
                    if (!entry.file_path.has_value() || entry.file_path.value().empty()) {
                        std::cerr << "Missing file_path for file log output\n";
                        continue;
                    }
                    const auto path = config_path.parent_path() / expand_log_path(entry.file_path.value(), module_name);
                    sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(path.string());
                }
                else {
                    std::cerr << "Unsupported log output: " << entry.output << '\n';
                    continue;
                }
                if (entry.format.has_value() && !entry.format.value().empty())
                    sink->set_pattern(log_pattern(entry.format.value()));
            }
            catch (const std::exception& error) {
                std::cerr << "Cannot initialize log output " << entry.output << ": " << error.what() << '\n';
                continue;
            }

            sink->set_level(threshold);
            sinks.push_back(std::move(sink));
            level = std::max(level, entry.level);
        }

        if (sinks.empty())
            return {};

        // async_logger keeps only a weak reference to its module's pool.
        auto pool = std::make_shared<spdlog::details::thread_pool>(8192, 1);
        auto logger = std::make_shared<spdlog::async_logger>(
            "common-utils", sinks.begin(), sinks.end(), pool, spdlog::async_overflow_policy::block);
        logger->set_level(to_spdlog_level(level));
        return { std::move(pool), std::move(logger), level };
    }
    catch (const std::exception& error) {
        std::cerr << "Cannot initialize logger: " << error.what() << '\n';
        return {};
    }

    static auto backend = init_logger();
    std::atomic<CULogLevel> g_log_level{backend.level};

    void log(CULogLevel level, const std::source_location& location, std::string_view message) {
        backend.logger->log(
            {
                location.file_name(),
                static_cast<int>(location.line()),
                location.function_name()
            },
            to_spdlog_level(level),
            { message.data(), message.size() }
        );
    }

    void log_impl(CULogLevel level, const std::source_location& location,
                  std::string_view format, std::format_args args) {
        spdlog::memory_buf_t message;
        try {
            std::vformat_to(std::back_inserter(message), format, args);
        }
        catch (const std::exception& error) {
            std::cerr << "Cannot format log message: " << error.what() << '\n';
            return;
        }
        backend.logger->log(
            {
                location.file_name(),
                static_cast<int>(location.line()),
                location.function_name()
            },
            to_spdlog_level(level),
            { message.data(), message.size() }
        );
    }
} // namespace CU::PrivateImplementation

// MSVC's _beginthreadex can hold a reference to the DLL containing the
// worker's entry point until the worker exits. FreeLibrary then releases
// only the host's reference, so the static pool destructor that would stop
// the worker never runs during unload. Break this cycle before FreeLibrary:
// joining the worker from DLL_PROCESS_DETACH risks a loader-lock deadlock.
void CU::shutdown_logger() noexcept {
    PrivateImplementation::g_log_level.store(E_LOG_LEVEL_OFF, std::memory_order_relaxed);
    // Drain queued messages and join the worker before closing the sinks.
    PrivateImplementation::backend.pool.reset();
    PrivateImplementation::backend.logger.reset();
}

#endif // ENABLE_CU_LOG_UTILS
