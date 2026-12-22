/* Copyright 2026 Hydrogen project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <hydrogen/logging.hpp>
#include <iostream>
#include <mutex>

namespace hydrogen {

namespace {

LogLevel g_level = LogLevel::Info;
std::mutex g_mutex;

const char* level_prefix(LogLevel level) {
    switch (level) {
        case LogLevel::Debug:   return "[DEBUG]";
        case LogLevel::Info:    return "[INFO]";
        case LogLevel::Warning: return "[WARN]";
        case LogLevel::Error:   return "[ERROR]";
    }
    return "[LOG]";
}

} // namespace

void log(LogLevel level, const std::string& message) {
    if (static_cast<int>(level) < static_cast<int>(g_level)) {
        return;
    }
    std::lock_guard<std::mutex> lock(g_mutex);
    std::cerr << level_prefix(level) << " " << message << "\n";
}

void log(const std::string& message) {
    log(LogLevel::Info, message);
}

void set_log_level(LogLevel level) {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_level = level;
}

LogLevel current_log_level() {
    std::lock_guard<std::mutex> lock(g_mutex);
    return g_level;
}

} // namespace hydrogen




