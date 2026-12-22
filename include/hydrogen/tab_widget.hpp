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
#include <vector>

namespace hydrogen {

class Window;

class TabWidget : public Widget {
public:
    TabWidget();
    ~TabWidget() override;

    int add_tab(const std::string& title, Widget& content);
    void set_current(int index);
    int current() const { return current_; }
    int tab_count() const { return (int)tabs_.size(); }
    std::string tab_title(int index) const;

    void on_change(std::function<void(int)> cb);

private:
    friend class Window;
    struct Tab {
        std::string title;
        Widget* widget = nullptr;
    };
    std::vector<Tab> tabs_;
    int current_ = 0;
    std::function<void(int)> change_handler_;
};

} // namespace hydrogen
