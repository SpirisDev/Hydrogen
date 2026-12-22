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

#include <windows.h>
#include <commctrl.h>
#include <string>
#include <unordered_map>
#include <hydrogen/widget.hpp>
#include <hydrogen/text_input.hpp>

namespace hydrogen::win32 {

bool init_common_controls();

inline std::wstring utf8_to_wide(const std::string& s) {
    if (s.empty()) return std::wstring();
    int needed = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    std::wstring result(needed, 0);
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), &result[0], needed);
    return result;
}

inline std::string wide_to_utf8(const std::wstring& ws) {
    if (ws.empty()) return std::string();
    int needed = WideCharToMultiByte(CP_UTF8, 0, ws.data(), (int)ws.size(), nullptr, 0, nullptr, nullptr);
    std::string result(needed, 0);
    WideCharToMultiByte(CP_UTF8, 0, ws.data(), (int)ws.size(), &result[0], needed, nullptr, nullptr);
    return result;
}

HWND make_button(HWND parent, int id, const std::string& text);
HWND make_label(HWND parent, int id, const std::string& text);
HWND make_edit(HWND parent, int id, hydrogen::TextInput::Mode mode, bool read_only);
HWND make_checkbox(HWND parent, int id, const std::string& text, bool checked);
HWND make_combobox(HWND parent, int id);
HWND make_progressbar(HWND parent, int id);
HWND make_trackbar(HWND parent, int id);
HWND make_tabcontrol(HWND parent, int id);
HWND make_listview(HWND parent, int id);
HWND make_treeview(HWND parent, int id);

void set_text(HWND hwnd, const std::string& text);
std::string get_text(HWND hwnd);
void set_edit_text(HWND hwnd, const std::string& text);
std::string get_edit_text(HWND hwnd);

}  // namespace hydrogen::win32
