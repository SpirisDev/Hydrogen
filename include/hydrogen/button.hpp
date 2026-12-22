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

class Button : public Widget {
public:
    explicit Button(const std::string& text = "");
    ~Button() override;

    void set_text(const std::string& text);
    const std::string& text() const;

    void on_click(std::function<void()> cb);

private:
    friend class Window;
    std::string text_;
    std::function<void()> click_handler_;
};

} // namespace hydrogen
