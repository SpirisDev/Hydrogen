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

#include <hydrogen/list_view.hpp>
#include <backends/win32/win32_backend.h>

namespace hydrogen {

ListView::ListView() = default;

ListView::~ListView() = default;

void ListView::add_column(const std::string& title) {
    columns_.push_back(title);
    if (native_handle() && parent()) {
        parent()->recreate_control(*this);
    }
}

void ListView::add_item(const Item& item) {
    items_.push_back(item);
    if (native_handle() && parent()) {
        parent()->recreate_control(*this);
    }
}

const ListView::Item& ListView::item(int index) const {
    static Item empty;
    if (index >= 0 && index < (int)items_.size()) return items_[index];
    return empty;
}

void ListView::set_selected(int index) {
    selected_ = index;
}

void ListView::clear() {
    items_.clear();
    selected_ = -1;
    if (native_handle() && parent()) {
        parent()->recreate_control(*this);
    }
}

void ListView::on_selection_changed(std::function<void(int)> cb) {
    selection_handler_ = std::move(cb);
}

} // namespace hydrogen
