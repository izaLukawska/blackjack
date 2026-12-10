#pragma once

#include <format>
#include <iostream>
#include <string_view>
#include <utility>

namespace blackjack {
    enum class LogLevel {
        debug,
        info,
        warn,
        error
    };

    class Logger {
        public:
            static void setLevel(const LogLevel level) {
                sMinLevel = level;
            }

            static LogLevel getLevel() {
                return sMinLevel;
            }

            template<typename... Args>
            static void log(const LogLevel level, const std::format_string<Args...> fmt, Args&&... args) {
                if(level < sMinLevel) {
                    return;
                }

                std::ostream& out{(level >= LogLevel::warn) ? std::cerr : std::cout};
                out << std::format("[{}] {}\n", levelTag(level), std::format(fmt, std::forward<Args>(args)...));
            }

            template<typename... Args>
            static void debug(const std::format_string<Args...> fmt, Args&&... args) {
                log(LogLevel::debug, fmt, std::forward<Args>(args)...);
            }

            template<typename... Args>
            static void info(const std::format_string<Args...> fmt, Args&&... args) {
                log(LogLevel::info, fmt, std::forward<Args>(args)...);
            }

            template<typename... Args>
            static void warn(const std::format_string<Args...> fmt, Args&&... args) {
                log(LogLevel::warn, fmt, std::forward<Args>(args)...);
            }

            template<typename... Args>
            static void error(const std::format_string<Args...> fmt, Args&&... args) {
                log(LogLevel::error, fmt, std::forward<Args>(args)...);
            }

        private:
            static inline LogLevel sMinLevel{LogLevel::info};

            static constexpr std::string_view levelTag(const LogLevel level) {
                switch(level) {
                    case LogLevel::debug:
                        return "DEBUG";
                    case LogLevel::info:
                        return "INFO";
                    case LogLevel::warn:
                        return "WARN";
                    case LogLevel::error:
                        return "ERROR";
                    default:
                        return "LOG";
                }
            }
    };
}
