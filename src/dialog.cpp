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

#include <hydrogen/dialog.hpp>
#include <backends/win32/win32_backend.h>
#include <windows.h>
#undef MessageBox
#include <shellapi.h>
#include <commdlg.h>
#include <shlobj.h>
#include <sstream>
#include <iomanip>

namespace hydrogen {

static std::wstring build_filter(const std::string& filter) {
    // Accept either the raw Windows null-separated format or a simple
    // "Description|pattern;Description|pattern" form.
    std::wstring result;
    if (filter.empty()) return result;

    std::stringstream ss(filter);
    std::string segment;
    bool first = true;
    while (std::getline(ss, segment, ';')) {
        auto pipe = segment.find('|');
        if (pipe == std::string::npos) {
            // Raw Windows filter segment; append as-is (wide).
            if (!first) result += L'\0';
            result += win32::utf8_to_wide(segment);
            first = false;
            continue;
        }
        std::string desc = segment.substr(0, pipe);
        std::string pat = segment.substr(pipe + 1);
        if (!first) result += L'\0';
        result += win32::utf8_to_wide(desc);
        result += L'\0';
        result += win32::utf8_to_wide(pat);
        first = false;
    }
    result += L'\0'; // terminating empty pair
    return result;
}

void MessageBox::show(const std::string& title, const std::string& message) {
    ::MessageBoxW(nullptr, win32::utf8_to_wide(message).c_str(),
                  win32::utf8_to_wide(title).c_str(), MB_OK | MB_ICONINFORMATION);
}

void MessageBox::show_error(const std::string& title, const std::string& message) {
    ::MessageBoxW(nullptr, win32::utf8_to_wide(message).c_str(),
                  win32::utf8_to_wide(title).c_str(), MB_OK | MB_ICONERROR);
}

void MessageBox::show_warning(const std::string& title, const std::string& message) {
    ::MessageBoxW(nullptr, win32::utf8_to_wide(message).c_str(),
                  win32::utf8_to_wide(title).c_str(), MB_OK | MB_ICONWARNING);
}

void MessageBox::show_info(const std::string& title, const std::string& message) {
    ::MessageBoxW(nullptr, win32::utf8_to_wide(message).c_str(),
                  win32::utf8_to_wide(title).c_str(), MB_OK | MB_ICONINFORMATION);
}

std::string FileDialog::open_file() {
    OPENFILENAMEW ofn{};
    wchar_t file[MAX_PATH] = L"";
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = nullptr;
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
    if (::GetOpenFileNameW(&ofn)) return win32::wide_to_utf8(file);
    return std::string();
}

std::string FileDialog::save_file() {
    OPENFILENAMEW ofn{};
    wchar_t file[MAX_PATH] = L"";
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = nullptr;
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT;
    if (::GetSaveFileNameW(&ofn)) return win32::wide_to_utf8(file);
    return std::string();
}

std::string FileDialog::open_file(const std::string& filter) {
    OPENFILENAMEW ofn{};
    wchar_t file[MAX_PATH] = L"";
    std::wstring flt = build_filter(filter);
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = nullptr;
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = flt.empty() ? nullptr : flt.c_str();
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
    if (::GetOpenFileNameW(&ofn)) return win32::wide_to_utf8(file);
    return std::string();
}

std::string FileDialog::save_file(const std::string& filter) {
    OPENFILENAMEW ofn{};
    wchar_t file[MAX_PATH] = L"";
    std::wstring flt = build_filter(filter);
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = nullptr;
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = flt.empty() ? nullptr : flt.c_str();
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT;
    if (::GetSaveFileNameW(&ofn)) return win32::wide_to_utf8(file);
    return std::string();
}

std::string DirectoryDialog::select_directory() {
    BROWSEINFOW bi{};
    bi.hwndOwner = nullptr;
    bi.lpszTitle = L"Select a folder";
    bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
    LPITEMIDLIST pidl = ::SHBrowseForFolderW(&bi);
    if (!pidl) return std::string();
    wchar_t path[MAX_PATH] = L"";
    bool ok = ::SHGetPathFromIDListW(pidl, path) == TRUE;
    ::CoTaskMemFree(pidl);
    if (!ok) return std::string();
    return win32::wide_to_utf8(path);
}

std::string ColorDialog::select_color() {
    CHOOSECOLORW cc{};
    static COLORREF custom[16] = {};
    COLORREF rgb = 0;
    cc.lStructSize = sizeof(cc);
    cc.hwndOwner = nullptr;
    cc.lpCustColors = custom;
    cc.rgbResult = rgb;
    cc.Flags = CC_RGBINIT | CC_FULLOPEN;
    if (::ChooseColorW(&cc)) {
        std::ostringstream oss;
        oss << "#" << std::hex << std::setw(2) << std::setfill('0')
            << (int)GetRValue(cc.rgbResult)
            << std::setw(2) << (int)GetGValue(cc.rgbResult)
            << std::setw(2) << (int)GetBValue(cc.rgbResult);
        return oss.str();
    }
    return std::string();
}

void AboutDialog::show(const std::string& title, const std::string& message) {
    MessageBox::show_info(title, message);
}

} // namespace hydrogen
