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

#include <hydrogen/checkbox.hpp>
#include <backends/win32/win32_backend.h>

namespace hydrogen {

Checkbox::Checkbox(const std::string& text) : text_(text) {}

Checkbox::~Checkbox() = default;

void Checkbox::set_text(const std::string& text) {
    text_ = text;
    if (void* nh = native_handle()) {
        win32::set_text(static_cast<HWND>(nh), text);
    }
}

const std::string& Checkbox::text() const { return text_; }

void Checkbox::set_checked(bool checked) {
    checked_ = checked;
    if (void* nh = native_handle()) {
        SendMessageW(static_cast<HWND>(nh), BM_SETCHECK,
                     checked ? BST_CHECKED : BST_UNCHECKED, 0);
    }
}

bool Checkbox::is_checked() const {
    if (void* nh = native_handle()) {
        LRESULT r = SendMessageW(static_cast<HWND>(nh), BM_GETCHECK, 0, 0);
        return r == BST_CHECKED;
    }
    return checked_;
}

void Checkbox::on_change(std::function<void(bool)> cb) {
    change_handler_ = std::move(cb);
}

} // namespace hydrogen

