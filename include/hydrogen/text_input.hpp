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

#include <hydrogen/widget.hpp>
#include <functional>
#include <string>

namespace hydrogen {

class Window;

class TextInput : public Widget {
public:
    enum class Mode {
        SingleLine,
        MultiLine,
        Password,
    };

    TextInput();
    ~TextInput() override;

    void set_text(const std::string& text);
    std::string get_text() const;
    void set_placeholder(const std::string& placeholder);
    void set_read_only(bool read_only);
    void set_mode(Mode mode);
    Mode mode() const;

    void on_change(std::function<void(const std::string&)> cb);

private:
    friend class Window;
    std::string text_;
    std::string placeholder_;
    Mode mode_ = Mode::SingleLine;
    std::function<void(const std::string&)> change_handler_;
};

} // namespace hydrogen
