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

#include <hydrogen/text_input.hpp>
#include <hydrogen/window.hpp>
#include <backends/win32/win32_backend.h>

namespace hydrogen {

TextInput::TextInput() = default;

TextInput::~TextInput() = default;

void TextInput::set_text(const std::string& text) {
    text_ = text;
    if (void* nh = native_handle()) {
        win32::set_edit_text(static_cast<HWND>(nh), text);
    }
}

std::string TextInput::get_text() const {
    if (void* nh = native_handle()) {
        return win32::get_edit_text(static_cast<HWND>(nh));
    }
    return text_;
}

void TextInput::set_placeholder(const std::string& placeholder) {
    placeholder_ = placeholder;
}

void TextInput::set_read_only(bool read_only) {
    if (void* nh = native_handle()) {
        SendMessageW(static_cast<HWND>(nh), EM_SETREADONLY,
                     (WPARAM)read_only ? 1 : 0, 0);
    }
}

void TextInput::set_mode(Mode mode) {
    mode_ = mode;
    // EDIT control styles (multi-line, password) are creation-time; recreate
    // the native control so the mode takes effect on an existing widget.
    if (native_handle()) {
        if (Window* p = parent()) {
            p->recreate_control(*this);
        }
    }
}

TextInput::Mode TextInput::mode() const { return mode_; }

void TextInput::on_change(std::function<void(const std::string&)> cb) {
    change_handler_ = std::move(cb);
}

} // namespace hydrogen

