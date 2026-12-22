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

#include <hydrogen/tab_widget.hpp>
#include <backends/win32/win32_backend.h>

namespace hydrogen {

TabWidget::TabWidget() = default;

TabWidget::~TabWidget() = default;

int TabWidget::add_tab(const std::string& title, Widget& content) {
    int index = (int)tabs_.size();
    tabs_.push_back({title, &content});
    if (void* nh = native_handle()) {
        TCITEMW item{};
        item.mask = TCIF_TEXT;
        std::wstring wtitle = win32::utf8_to_wide(title);
        item.pszText = (LPWSTR)wtitle.c_str();
        SendMessageW(static_cast<HWND>(nh), TCM_INSERTITEM, (WPARAM)index, (LPARAM)&item);
    }
    return index;
}

void TabWidget::set_current(int index) {
    current_ = index;
    if (void* nh = native_handle()) {
        SendMessageW(static_cast<HWND>(nh), TCM_SETCURSEL, (WPARAM)index, 0);
    }
}

std::string TabWidget::tab_title(int index) const {
    if (index >= 0 && index < (int)tabs_.size()) return tabs_[index].title;
    return std::string();
}

void TabWidget::on_change(std::function<void(int)> cb) {
    change_handler_ = std::move(cb);
}

} // namespace hydrogen

