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

class ListView : public Widget {
public:
    struct Item {
        std::vector<std::string> columns;
        int user_data = 0;
    };

    ListView();
    ~ListView() override;

    void add_column(const std::string& title);
    void add_item(const Item& item);
    int item_count() const { return (int)items_.size(); }
    const Item& item(int index) const;
    void set_selected(int index);
    int selected_index() const { return selected_; }
    void clear();

    void on_selection_changed(std::function<void(int)> cb);

private:
    friend class Window;
    std::vector<std::string> columns_;
    std::vector<Item> items_;
    int selected_ = -1;
    std::function<void(int)> selection_handler_;
};

} // namespace hydrogen
