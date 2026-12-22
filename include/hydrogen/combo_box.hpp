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

class ComboBox : public Widget {
public:
    ComboBox();
    ~ComboBox() override;

    void add_item(const std::string& item);
    void add_item(const std::string& item, int user_data);
    void clear_items();
    int item_count() const;
    std::string item_text(int index) const;
    void set_selected(int index);
    int selected_index() const;

    void on_change(std::function<void(int)> cb);

private:
    friend class Window;
    std::vector<std::string> items_;
    int selected_ = -1;
    std::function<void(int)> change_handler_;
};

} // namespace hydrogen
