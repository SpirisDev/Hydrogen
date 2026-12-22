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

#include <hydrogen/widget.hpp>
#include <hydrogen/window.hpp>
#include <backends/win32/win32_backend.h>
#include <windows.h>
#include <algorithm>

namespace hydrogen {

class Widget::Impl {
public:
    Window* parent = nullptr;
    void* native_handle = nullptr;
    bool visible = true;
    bool enabled = true;
    int x = 0;
    int y = 0;
    int width = 100;
    int height = 30;
    std::string tooltip;
    int id = 0;

    // Font
    std::string font_family = "Segoe UI";
    int font_size_pt = 9;
    HFONT font = nullptr;

    // Colors
    COLORREF background_color = RGB(255, 255, 255);
    COLORREF foreground_color = RGB(0, 0, 0);
    bool has_background_color = false;
    bool has_foreground_color = false;
    HBRUSH background_brush = nullptr;

    // Layout hints
    SizePolicy h_policy = SizePolicy::Preferred;
    SizePolicy v_policy = SizePolicy::Preferred;
    int stretch = 0;
    int min_width = 0;
    int min_height = 0;
    int max_width = 0;
    int max_height = 0;
};

Widget::Widget() : impl_(std::make_unique<Impl>()) {}

Widget::~Widget() {
    if (impl_->font) {
        DeleteObject(impl_->font);
    }
    if (impl_->background_brush) {
        DeleteObject(impl_->background_brush);
    }
    if (impl_->parent) {
        impl_->parent->unregister_widget(*this);
    }
}

static HFONT create_font(const std::string& family, int size_pt) {
    HDC screen_dc = GetDC(nullptr);
    int log_pixels_y = screen_dc ? GetDeviceCaps(screen_dc, LOGPIXELSY) : 96;
    if (screen_dc) ReleaseDC(nullptr, screen_dc);
    int height = -MulDiv(size_pt, log_pixels_y, 72);
    return CreateFontW(height, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                       DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                       DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                       win32::utf8_to_wide(family).c_str());
}

void Widget::set_font(const std::string& family, int size_pt) {
    impl_->font_family = family;
    impl_->font_size_pt = size_pt;
    if (impl_->font) {
        DeleteObject(impl_->font);
    }
    impl_->font = create_font(family, size_pt);
    if (void* nh = impl_->native_handle) {
        ::SendMessageW(static_cast<HWND>(nh), WM_SETFONT,
                       (WPARAM)impl_->font, MAKELPARAM(TRUE, 0));
    }
}

void Widget::set_font_size(int size_pt) {
    set_font(impl_->font_family, size_pt);
}

std::string Widget::font_family() const { return impl_->font_family; }

int Widget::font_size() const { return impl_->font_size_pt; }

void Widget::set_background_color(int r, int g, int b) {
    impl_->background_color = RGB(r, g, b);
    impl_->has_background_color = true;
    if (impl_->background_brush) {
        DeleteObject(impl_->background_brush);
    }
    impl_->background_brush = CreateSolidBrush(impl_->background_color);
}

void Widget::set_foreground_color(int r, int g, int b) {
    impl_->foreground_color = RGB(r, g, b);
    impl_->has_foreground_color = true;
}

void Widget::background_color(int& r, int& g, int& b) const {
    COLORREF c = impl_->background_color;
    r = GetRValue(c);
    g = GetGValue(c);
    b = GetBValue(c);
}

void Widget::foreground_color(int& r, int& g, int& b) const {
    COLORREF c = impl_->foreground_color;
    r = GetRValue(c);
    g = GetGValue(c);
    b = GetBValue(c);
}

HBRUSH Widget::background_brush() const {
    return impl_->background_brush;
}

bool Widget::has_background_color() const {
    return impl_->has_background_color;
}

void Widget::show() {
    impl_->visible = true;
    if (void* nh = impl_->native_handle) {
        ::ShowWindow(static_cast<HWND>(nh), SW_SHOW);
    }
}

void Widget::hide() {
    impl_->visible = false;
    if (void* nh = impl_->native_handle) {
        ::ShowWindow(static_cast<HWND>(nh), SW_HIDE);
    }
}

bool Widget::is_visible() const { return impl_->visible; }

void Widget::enable() {
    impl_->enabled = true;
    if (void* nh = impl_->native_handle) {
        ::EnableWindow(static_cast<HWND>(nh), TRUE);
    }
}

void Widget::disable() {
    impl_->enabled = false;
    if (void* nh = impl_->native_handle) {
        ::EnableWindow(static_cast<HWND>(nh), FALSE);
    }
}

bool Widget::is_enabled() const { return impl_->enabled; }

void Widget::set_size(int width, int height) {
    impl_->width = width;
    impl_->height = height;
}

void Widget::set_position(int x, int y) {
    impl_->x = x;
    impl_->y = y;
}

Size Widget::size() const { return {impl_->width, impl_->height}; }
Point Widget::position() const { return {impl_->x, impl_->y}; }

void Widget::set_tooltip(const std::string& text) { impl_->tooltip = text; }
const std::string& Widget::tooltip() const { return impl_->tooltip; }

Window* Widget::parent() const { return impl_->parent; }
void Widget::set_parent(Window* parent) { impl_->parent = parent; }

int Widget::id() const { return impl_->id; }
void Widget::set_id(int id) { impl_->id = id; }

void* Widget::native_handle() const { return impl_->native_handle; }
void Widget::set_native_handle(void* handle) { impl_->native_handle = handle; }

void Widget::set_size_policy(SizePolicy horizontal, SizePolicy vertical) {
    impl_->h_policy = horizontal;
    impl_->v_policy = vertical;
}

Widget::SizePolicy Widget::size_policy_horizontal() const {
    return impl_->h_policy;
}

Widget::SizePolicy Widget::size_policy_vertical() const {
    return impl_->v_policy;
}

void Widget::set_stretch(int stretch) { impl_->stretch = stretch; }

int Widget::stretch() const { return impl_->stretch; }

void Widget::set_minimum_size(int width, int height) {
    impl_->min_width = width;
    impl_->min_height = height;
}

void Widget::set_maximum_size(int width, int height) {
    impl_->max_width = width;
    impl_->max_height = height;
}

Size Widget::minimum_size() const { return {impl_->min_width, impl_->min_height}; }

Size Widget::maximum_size() const { return {impl_->max_width, impl_->max_height}; }

void* Widget::font_handle() const { return impl_->font; }

} // namespace hydrogen




