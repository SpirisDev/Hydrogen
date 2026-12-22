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

#include <hydrogen/combo_box.hpp>
#include <backends/win32/win32_backend.h>

namespace hydrogen {

ComboBox::ComboBox() = default;

ComboBox::~ComboBox() = default;

void ComboBox::add_item(const std::string& item) {
    items_.push_back(item);
    if (void* nh = native_handle()) {
        SendMessageW(static_cast<HWND>(nh), CB_ADDSTRING, 0,
                     (LPARAM)win32::utf8_to_wide(item).c_str());
    }
}

void ComboBox::add_item(const std::string& item, int /*user_data*/) {
    items_.push_back(item);
    if (void* nh = native_handle()) {
        int index = (int)SendMessageW(static_cast<HWND>(nh), CB_ADDSTRING, 0,
                     (LPARAM)win32::utf8_to_wide(item).c_str());
        SendMessageW(static_cast<HWND>(nh), CB_SETITEMDATA, (WPARAM)index, (LPARAM)0);
    }
}

void ComboBox::clear_items() {
    items_.clear();
    selected_ = -1;
    if (void* nh = native_handle()) {
        SendMessageW(static_cast<HWND>(nh), CB_RESETCONTENT, 0, 0);
    }
}

int ComboBox::item_count() const { return (int)items_.size(); }

std::string ComboBox::item_text(int index) const {
    if (index >= 0 && index < (int)items_.size()) return items_[index];
    return std::string();
}

void ComboBox::set_selected(int index) {
    if (index < -1 || index >= (int)items_.size()) {
        index = -1;
    }
    selected_ = index;
    if (void* nh = native_handle()) {
        SendMessageW(static_cast<HWND>(nh), CB_SETCURSEL, (WPARAM)index, 0);
    }
}

int ComboBox::selected_index() const { return selected_; }

void ComboBox::on_change(std::function<void(int)> cb) {
    change_handler_ = std::move(cb);
}

} // namespace hydrogen

