#pragma once

#include <concepts>
#include <fstream>
#include <mutex>
#include <string>

namespace game {

template <typename T>
concept Logger = requires(T logger, const std::string& data) {
    { logger.Log(data) } -> std::same_as<void>;
};

class ConsoleLogger {
private:
    std::mutex cout_mutex_;

public:
    void Log(const std::string& data);
};

class FileLogger {
private:
    std::mutex file_mutex_;
    std::ofstream out_;

public:
    FileLogger(std::string_view file_name);

    void Log(const std::string& data);
};

} // namespace game
