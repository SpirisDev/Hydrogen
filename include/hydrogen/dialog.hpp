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

#pragma once

#undef MessageBox

#include <string>
#include <vector>

namespace hydrogen {

class MessageBox {
public:
    static void show(const std::string& title,
                     const std::string& message);
    static void show_error(const std::string& title,
                           const std::string& message);
    static void show_warning(const std::string& title,
                             const std::string& message);
    static void show_info(const std::string& title,
                          const std::string& message);
};

class FileDialog {
public:
    static std::string open_file();
    static std::string save_file();
    static std::string open_file(const std::string& filter);
    static std::string save_file(const std::string& filter);
};

class DirectoryDialog {
public:
    static std::string select_directory();
};

class ColorDialog {
public:
    static std::string select_color();
};

class AboutDialog {
public:
    static void show(const std::string& title,
                     const std::string& message);
};

} // namespace hydrogen


