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

class Checkbox : public Widget {
public:
    explicit Checkbox(const std::string& text = "");
    ~Checkbox() override;

    void set_text(const std::string& text);
    const std::string& text() const;
    void set_checked(bool checked);
    bool is_checked() const;

    void on_change(std::function<void(bool)> cb);

private:
    friend class Window;
    std::string text_;
    bool checked_ = false;
    std::function<void(bool)> change_handler_;
};

} // namespace hydrogen
