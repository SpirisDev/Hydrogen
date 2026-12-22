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

#include <backends/win32/win32_backend.h>
#include <hydrogen/logging.hpp>
#include <windowsx.h>

namespace hydrogen::win32 {

bool init_common_controls() {
    INITCOMMONCONTROLSEX icc{};
    icc.dwSize = sizeof(icc);
    icc.dwICC = ICC_WIN95_CLASSES | ICC_STANDARD_CLASSES |
                ICC_LISTVIEW_CLASSES | ICC_TREEVIEW_CLASSES |
                ICC_TAB_CLASSES | ICC_PROGRESS_CLASS | ICC_BAR_CLASSES;
    return InitCommonControlsEx(&icc) == TRUE;
}

HWND make_button(HWND parent, int id, const std::string& text) {
    return CreateWindowW(L"BUTTON", utf8_to_wide(text).c_str(),
                         WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                         0, 0, 100, 30, parent, (HMENU)(INT_PTR)id,
                         GetModuleHandleW(nullptr), nullptr);
}

HWND make_label(HWND parent, int id, const std::string& text) {
    return CreateWindowW(L"STATIC", utf8_to_wide(text).c_str(),
                         WS_VISIBLE | WS_CHILD | SS_LEFT,
                         0, 0, 100, 20, parent, (HMENU)(INT_PTR)id,
                         GetModuleHandleW(nullptr), nullptr);
}

HWND make_edit(HWND parent, int id, hydrogen::TextInput::Mode mode, bool read_only) {
    DWORD style = WS_TABSTOP | WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL;
    if (mode == hydrogen::TextInput::Mode::MultiLine) {
        style |= ES_MULTILINE | ES_WANTRETURN | WS_VSCROLL;
    }
    if (mode == hydrogen::TextInput::Mode::Password) {
        style |= ES_PASSWORD;
    }
    if (read_only) {
        style |= ES_READONLY;
    }
    return CreateWindowW(L"EDIT", L"",
                         style,
                         0, 0, 150, 25, parent, (HMENU)(INT_PTR)id,
                         GetModuleHandleW(nullptr), nullptr);
}

HWND make_checkbox(HWND parent, int id, const std::string& text, bool checked) {
    DWORD style = WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX;
    HWND hwnd = CreateWindowW(L"BUTTON", utf8_to_wide(text).c_str(),
                              style,
                              0, 0, 120, 25, parent, (HMENU)(INT_PTR)id,
                              GetModuleHandleW(nullptr), nullptr);
    if (checked) {
        SendMessageW(hwnd, BM_SETCHECK, (WPARAM)BST_CHECKED, 0);
    }
    return hwnd;
}

HWND make_combobox(HWND parent, int id) {
    return CreateWindowW(L"COMBOBOX", L"",
                         WS_TABSTOP | WS_VISIBLE | WS_CHILD |
                             CBS_DROPDOWNLIST | WS_VSCROLL,
                         0, 0, 150, 200, parent, (HMENU)(INT_PTR)id,
                         GetModuleHandleW(nullptr), nullptr);
}

HWND make_progressbar(HWND parent, int id) {
    return CreateWindowW(L"msctls_progress32", L"",
                         WS_VISIBLE | WS_CHILD,
                         0, 0, 200, 22, parent, (HMENU)(INT_PTR)id,
                         GetModuleHandleW(nullptr), nullptr);
}

HWND make_trackbar(HWND parent, int id) {
    return CreateWindowW(L"msctls_trackbar32", L"",
                         WS_TABSTOP | WS_VISIBLE | WS_CHILD | TBS_AUTOTICKS,
                         0, 0, 200, 30, parent, (HMENU)(INT_PTR)id,
                         GetModuleHandleW(nullptr), nullptr);
}

HWND make_tabcontrol(HWND parent, int id) {
    return CreateWindowW(L"SysTabControl32", L"",
                         WS_TABSTOP | WS_VISIBLE | WS_CHILD | TCS_TABS,
                         0, 0, 200, 150, parent, (HMENU)(INT_PTR)id,
                         GetModuleHandleW(nullptr), nullptr);
}

HWND make_listview(HWND parent, int id) {
    return CreateWindowW(L"SysListView32", L"",
                         WS_TABSTOP | WS_VISIBLE | WS_CHILD | LVS_REPORT,
                         0, 0, 200, 150, parent, (HMENU)(INT_PTR)id,
                         GetModuleHandleW(nullptr), nullptr);
}

HWND make_treeview(HWND parent, int id) {
    return CreateWindowW(L"SysTreeView32", L"",
                         WS_TABSTOP | WS_VISIBLE | WS_CHILD | TVS_HASLINES | TVS_LINESATROOT | TVS_SHOWSELALWAYS,
                         0, 0, 200, 150, parent, (HMENU)(INT_PTR)id,
                         GetModuleHandleW(nullptr), nullptr);
}

void set_text(HWND hwnd, const std::string& text) {
    SetWindowTextW(hwnd, utf8_to_wide(text).c_str());
}

std::string get_text(HWND hwnd) {
    int len = GetWindowTextLengthW(hwnd);
    if (len == 0) return std::string();
    std::wstring buf(len + 1, 0);
    int copied = GetWindowTextW(hwnd, &buf[0], len + 1);
    if (copied <= 0) return std::string();
    buf.resize(static_cast<size_t>(copied));
    return wide_to_utf8(buf);
}

void set_edit_text(HWND hwnd, const std::string& text) {
    SetWindowTextW(hwnd, utf8_to_wide(text).c_str());
}

std::string get_edit_text(HWND hwnd) {
    int len = GetWindowTextLengthW(hwnd);
    if (len == 0) return std::string();
    std::wstring buf(len + 1, 0);
    int copied = GetWindowTextW(hwnd, &buf[0], len + 1);
    if (copied <= 0) return std::string();
    buf.resize(static_cast<size_t>(copied));
    std::string result = wide_to_utf8(buf);
    // Windows EDIT controls store line endings as CRLF. Normalize to LF and
    // drop a trailing carriage return so get_text() mirrors what was set.
    std::string normalized;
    normalized.reserve(result.size());
    for (size_t i = 0; i < result.size(); ++i) {
        if (result[i] == '\r') {
            if (i + 1 < result.size() && result[i + 1] == '\n') {
                normalized += '\n';
                ++i;
            }
            // else drop lone \r
        } else {
            normalized += result[i];
        }
    }
    while (!normalized.empty() &&
           (normalized.back() == '\r' || normalized.back() == '\n')) {
        normalized.pop_back();
    }
    return normalized;
}

}  // namespace hydrogen::win32


