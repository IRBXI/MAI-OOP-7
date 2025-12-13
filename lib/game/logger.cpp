#include "logger.hpp"

#include <fstream>
#include <iostream>

namespace game {

void ConsoleLogger::Log(const std::string& data) {
    std::lock_guard<std::mutex> lock(cout_mutex_);
    std::cout << data << std::endl;
}

FileLogger::FileLogger(std::string_view file_name) : out_(file_name.data()) {};

void FileLogger::Log(const std::string& data) {
    std::lock_guard<std::mutex> lock(file_mutex_);
    out_ << data << std::endl;
}

}; // namespace game
