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

#include <hydrogen/window.hpp>
#include <hydrogen/app.hpp>
#include <hydrogen/layout.hpp>
#include <hydrogen/button.hpp>
#include <hydrogen/label.hpp>
#include <hydrogen/checkbox.hpp>
#include <hydrogen/combo_box.hpp>
#include <hydrogen/text_input.hpp>
#include <hydrogen/progress_bar.hpp>
#include <hydrogen/slider.hpp>
#include <hydrogen/tab_widget.hpp>
#include <hydrogen/list_view.hpp>
#include <hydrogen/tree_view.hpp>
#include <backends/win32/win32_backend.h>
#include <hydrogen/logging.hpp>
#include <windows.h>
#include <uxtheme.h>
#include <unordered_map>
#include <algorithm>

namespace hydrogen {

class Window::Impl {
public:
    HINSTANCE instance = nullptr;
    HWND hwnd = nullptr;
    std::string title;
    int width = 800;
    int height = 600;
    int min_width = 0;
    int min_height = 0;
    int max_width = 0;
    int max_height = 0;
    bool resizable = true;
    bool maximized = false;
    bool minimized = false;
    bool visible = true;
    App* app = nullptr;
    int margin_left = 9;
    int margin_top = 9;
    int spacing = 6;

    // Widget routing by native handle and control id.
    std::unordered_map<HWND, Widget*> hwnd_map;
    std::unordered_map<int, Widget*> id_map;
};

namespace {

LRESULT CALLBACK hydrogen_wnd_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    Window* win = nullptr;
    if (msg == WM_NCCREATE) {
        CREATESTRUCTW* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
        win = static_cast<Window*>(cs->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(win));
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }

    win = reinterpret_cast<Window*>(
        GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (win) {
        return win->handle_message(hwnd, msg, wParam, lParam);
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

} // namespace

LRESULT Window::handle_message(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_COMMAND: {
            HWND ctrl = (HWND)lParam;
            int notify = HIWORD(wParam);
            auto it = impl_->hwnd_map.find(ctrl);
            if (it != impl_->hwnd_map.end()) {
                Widget* w = it->second;
                if (notify == BN_CLICKED) {
                    if (auto* b = dynamic_cast<Button*>(w)) {
                        if (b->click_handler_) b->click_handler_();
                    } else if (auto* c = dynamic_cast<Checkbox*>(w)) {
                        // BS_AUTOCHECKBOX already toggled the state; read it back.
                        LRESULT state = SendMessageW(ctrl, BM_GETCHECK, 0, 0);
                        bool checked = (state == BST_CHECKED);
                        c->set_checked(checked);
                        if (c->change_handler_) c->change_handler_(checked);
                    }
                } else if (notify == EN_CHANGE) {
                    if (auto* t = dynamic_cast<TextInput*>(w)) {
                        std::string native_text = win32::get_edit_text(ctrl);
                        t->text_ = native_text;
                        if (t->change_handler_) t->change_handler_(native_text);
                    }
                } else if (notify == CBN_SELCHANGE) {
                    if (auto* cb = dynamic_cast<ComboBox*>(w)) {
                        int sel = (int)SendMessageW(ctrl, CB_GETCURSEL, 0, 0);
                        cb->set_selected(sel);
                        if (cb->change_handler_) cb->change_handler_(sel);
                    }
                }
            }
            return 0;
        }
        case WM_NOTIFY: {
            NMHDR* hdr = (NMHDR*)lParam;
            auto it = impl_->hwnd_map.find(hdr->hwndFrom);
            if (it != impl_->hwnd_map.end()) {
                Widget* w = it->second;
                if (auto* tw = dynamic_cast<TabWidget*>(w)) {
                    if (hdr->code == TCN_SELCHANGE) {
                        int sel = (int)SendMessageW(hdr->hwndFrom, TCM_GETCURSEL, 0, 0);
                        tw->current_ = sel;
                        for (int i = 0; i < (int)tw->tabs_.size(); ++i) {
                            bool show = (i == sel);
                            if (show) tw->tabs_[i].widget->show();
                            else tw->tabs_[i].widget->hide();
                            if (tw->tabs_[i].widget->native_handle()) {
                                ::ShowWindow(static_cast<HWND>(tw->tabs_[i].widget->native_handle()),
                                             show ? SW_SHOW : SW_HIDE);
                            }
                        }
                        layout_children();
                        if (tw->change_handler_) tw->change_handler_(sel);
                    }
                } else if (auto* lv = dynamic_cast<ListView*>(w)) {
                    if (hdr->code == LVN_ITEMCHANGED) {
                        LPNMLISTVIEW pnmlv = (LPNMLISTVIEW)lParam;
                        if ((pnmlv->uNewState & LVIS_SELECTED) &&
                            !(pnmlv->uOldState & LVIS_SELECTED)) {
                            lv->selected_ = pnmlv->iItem;
                            if (lv->selection_handler_) lv->selection_handler_(pnmlv->iItem);
                        }
                    }
                } else if (auto* tv = dynamic_cast<TreeView*>(w)) {
                    if (hdr->code == TVN_SELCHANGED) {
                        LPNMTREEVIEW pnm = (LPNMTREEVIEW)lParam;
                        HTREEITEM h = pnm->itemNew.hItem;
                        TVITEMW item{};
                        item.mask = TVIF_PARAM;
                        item.hItem = h;
                        SendMessageW(hdr->hwndFrom, TVM_GETITEM, 0, (LPARAM)&item);
                        int id = (int)item.lParam;
                        tv->selected_id_ = id;
                        if (tv->selection_handler_) tv->selection_handler_(id);
                    }
                }
            }
            return 0;
        }
        case WM_HSCROLL:
        case WM_VSCROLL: {
            HWND ctrl = (HWND)lParam;
            auto it = impl_->hwnd_map.find(ctrl);
            if (it != impl_->hwnd_map.end()) {
                if (auto* s = dynamic_cast<Slider*>(it->second)) {
                    int pos = (int)SendMessageW(ctrl, TBM_GETPOS, 0, 0);
                    s->value_ = pos;
                    if (s->change_handler_) s->change_handler_(pos);
                }
            }
            return 0;
        }
        case WM_SIZE: {
            int w = LOWORD(lParam);
            int h = HIWORD(lParam);
            impl_->width = w;
            impl_->height = h;
            if (wParam == SIZE_MAXIMIZED) {
                impl_->maximized = true;
                impl_->minimized = false;
            } else if (wParam == SIZE_MINIMIZED) {
                impl_->minimized = true;
                impl_->maximized = false;
            } else {
                impl_->maximized = false;
                impl_->minimized = false;
            }
            layout_children();
            resize_signal_.emit(w, h);
            return 0;
        }
        case WM_CLOSE: {
            close_signal_.emit();
            DestroyWindow(hwnd);
            return 0;
        }
        case WM_DESTROY: {
            if (impl_->app && impl_->app->main_window() == this) {
                impl_->app->quit(0);
            }
            return 0;
        }
        case WM_GETMINMAXINFO: {
            MINMAXINFO* mmi = (MINMAXINFO*)lParam;
            if (impl_->min_width > 0 || impl_->min_height > 0) {
                mmi->ptMinTrackSize.x = impl_->min_width > 0 ? impl_->min_width : 100;
                mmi->ptMinTrackSize.y = impl_->min_height > 0 ? impl_->min_height : 100;
            }
            if (impl_->max_width > 0 || impl_->max_height > 0) {
                mmi->ptMaxTrackSize.x = impl_->max_width;
                mmi->ptMaxTrackSize.y = impl_->max_height;
            }
            return 0;
        }
        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORLISTBOX:
        case WM_CTLCOLORBTN:
        case WM_CTLCOLORSCROLLBAR: {
            HWND ctrl = (HWND)lParam;
            auto it = impl_->hwnd_map.find(ctrl);
            if (it != impl_->hwnd_map.end()) {
                Widget* w = it->second;
                if (w->has_background_color() && w->background_brush()) {
                    return (LRESULT)w->background_brush();
                }
            }
            break;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

Window::Window() : impl_(std::make_unique<Impl>()), next_id_(1000) {
    impl_->instance = GetModuleHandleW(nullptr);
    win32::init_common_controls();
}

Window::Window(const std::string& title, int width, int height) : Window() {
    impl_->title = title;
    impl_->width = width;
    impl_->height = height;
}

Window::~Window() {
    if (impl_->hwnd) {
        DestroyWindow(impl_->hwnd);
    }
}

void Window::show() {
    if (!impl_->hwnd) {
        create_window();
    }
    // Realize any widgets added before the window existed.
    for (Widget* w : widgets_) {
        if (!w->native_handle()) {
            create_native_control(*w);
        }
    }
    ::ShowWindow(impl_->hwnd, SW_SHOW);
    ::UpdateWindow(impl_->hwnd);
    layout_children();
    impl_->visible = true;
}

void Window::hide() {
    if (impl_->hwnd) {
        ::ShowWindow(impl_->hwnd, SW_HIDE);
    }
    impl_->visible = false;
}

void Window::close() {
    if (impl_->hwnd) {
        ::PostMessageW(impl_->hwnd, WM_CLOSE, 0, 0);
    }
}

void Window::resize(int width, int height) {
    impl_->width = width;
    impl_->height = height;
    if (impl_->hwnd) {
        ::SetWindowPos(impl_->hwnd, nullptr, 0, 0, width, height,
                       SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
        layout_children();
    }
}

void Window::set_title(const std::string& title) {
    impl_->title = title;
    if (impl_->hwnd) {
        ::SetWindowTextW(impl_->hwnd, win32::utf8_to_wide(title).c_str());
    }
}

void Window::set_icon(const std::string& /*icon_path*/) {
    // TODO: load icon from path.
}

void Window::set_layout(Layout* layout) {
    layout_ = layout;
    layout_children();
}

void Window::add(Widget& widget) {
    // Reject duplicate registrations.
    if (std::find(widgets_.begin(), widgets_.end(), &widget) != widgets_.end()) {
        return;
    }

    widgets_.push_back(&widget);
    widget.set_parent(this);
    widget.set_id(next_id_++);

    // Defer native control creation until the window HWND exists (show()).
    if (!impl_->hwnd) {
        return;
    }

    create_native_control(widget);
    layout_children();
}

void Window::remove(Widget& widget) {
    unregister_widget(widget);
}

void Window::unregister_widget(Widget& widget) {
    HWND hwnd = static_cast<HWND>(widget.native_handle());
    if (hwnd) {
        impl_->hwnd_map.erase(hwnd);
        ::DestroyWindow(hwnd);
        widget.set_native_handle(nullptr);
    }
    impl_->id_map.erase(widget.id());

    auto it = std::find(widgets_.begin(), widgets_.end(), &widget);
    if (it != widgets_.end()) {
        widgets_.erase(it);
    }

    widget.set_parent(nullptr);
    if (layout_) {
        layout_->remove(widget);
    }
    layout_children();
}

void Window::recreate_control(Widget& widget) {
    HWND old = static_cast<HWND>(widget.native_handle());
    if (old) {
        impl_->hwnd_map.erase(old);
        ::DestroyWindow(old);
        widget.set_native_handle(nullptr);
    }
    impl_->id_map.erase(widget.id());
    create_native_control(widget);
}

bool Window::is_visible() const { return impl_->visible; }
bool Window::is_maximized() const { return impl_->maximized; }
bool Window::is_minimized() const { return impl_->minimized; }

void* Window::native_handle() const { return impl_->hwnd; }

Signal<>& Window::on_close() { return close_signal_; }
Signal<int, int>& Window::on_resize() { return resize_signal_; }

void Window::set_app(App* app) {
    impl_->app = app;
}

void Window::layout_children() {
    if (!impl_->hwnd) return;
    RECT rect;
    GetClientRect(impl_->hwnd, &rect);

    if (layout_) {
        layout_->arrange(*this);
    } else {
        // Default vertical stacking with sensible spacing.
        int y = impl_->margin_top;
        for (Widget* w : widgets_) {
            if (!w->is_visible()) continue;
            Size s = w->size();
            w->set_position(impl_->margin_left, y);
            HWND wh = static_cast<HWND>(w->native_handle());
            if (wh) {
                ::SetWindowPos(wh, nullptr, impl_->margin_left, y, s.width, s.height,
                               SWP_NOZORDER | SWP_NOACTIVATE);
            }
            y += s.height + impl_->spacing;
        }
    }
}

void Window::register_widget(Widget& /*widget*/) {}

void Window::create_native_control(Widget& widget) {
    int id = widget.id();
    HWND hwnd = nullptr;
    if (auto* b = dynamic_cast<Button*>(&widget)) {
        hwnd = win32::make_button(impl_->hwnd, id, b->text());
    } else if (auto* l = dynamic_cast<Label*>(&widget)) {
        hwnd = win32::make_label(impl_->hwnd, id, l->text());
    } else if (auto* c = dynamic_cast<Checkbox*>(&widget)) {
        hwnd = win32::make_checkbox(impl_->hwnd, id, c->text(), c->is_checked());
    } else if (auto* cb = dynamic_cast<ComboBox*>(&widget)) {
        hwnd = win32::make_combobox(impl_->hwnd, id);
        for (int i = 0; i < cb->item_count(); ++i) {
            std::wstring witem = win32::utf8_to_wide(cb->item_text((int)i));
            SendMessageW(hwnd, CB_ADDSTRING, 0, (LPARAM)witem.c_str());
        }
        if (cb->selected_index() >= 0) {
            SendMessageW(hwnd, CB_SETCURSEL, (WPARAM)cb->selected_index(), 0);
        }
    } else if (auto* t = dynamic_cast<TextInput*>(&widget)) {
        hwnd = win32::make_edit(impl_->hwnd, id, t->mode(), false);
        win32::set_edit_text(hwnd, t->get_text());
    } else if (auto* p = dynamic_cast<ProgressBar*>(&widget)) {
        hwnd = win32::make_progressbar(impl_->hwnd, id);
        SendMessageW(hwnd, PBM_SETRANGE, 0, MAKELPARAM(p->min(), p->max()));
        SendMessageW(hwnd, PBM_SETPOS, (WPARAM)p->value(), 0);
    } else if (auto* s = dynamic_cast<Slider*>(&widget)) {
        hwnd = win32::make_trackbar(impl_->hwnd, id);
        SendMessageW(hwnd, TBM_SETRANGE, (WPARAM)TRUE, MAKELPARAM(s->min(), s->max()));
        SendMessageW(hwnd, TBM_SETPOS, (WPARAM)TRUE, (LPARAM)s->value());
    } else if (auto* tw = dynamic_cast<TabWidget*>(&widget)) {
        hwnd = win32::make_tabcontrol(impl_->hwnd, id);
        for (int i = 0; i < tw->tab_count(); ++i) {
            TCITEMW item{};
            item.mask = TCIF_TEXT;
            std::wstring wtitle = win32::utf8_to_wide(tw->tab_title(i));
            item.pszText = (LPWSTR)wtitle.c_str();
            SendMessageW(hwnd, TCM_INSERTITEM, (WPARAM)i, (LPARAM)&item);
        }
    } else if (auto* lv = dynamic_cast<ListView*>(&widget)) {
        hwnd = win32::make_listview(impl_->hwnd, id);
        for (size_t i = 0; i < lv->columns_.size(); ++i) {
            LVCOLUMNW col{};
            col.mask = LVCF_TEXT | LVCF_WIDTH;
            std::wstring wcol = win32::utf8_to_wide(lv->columns_[i]);
            col.pszText = (LPWSTR)wcol.c_str();
            col.cx = 100;
            SendMessageW(hwnd, LVM_INSERTCOLUMN, (WPARAM)i, (LPARAM)&col);
        }
        for (size_t i = 0; i < lv->items_.size(); ++i) {
            LVITEMW it{};
            it.mask = LVIF_TEXT;
            it.iItem = (int)i;
            it.iSubItem = 0;
            std::wstring witem = win32::utf8_to_wide(lv->items_[i].columns.empty()
                ? std::string() : lv->items_[i].columns[0]);
            it.pszText = (LPWSTR)witem.c_str();
            SendMessageW(hwnd, LVM_INSERTITEM, 0, (LPARAM)&it);
            for (size_t s = 1; s < lv->items_[i].columns.size(); ++s) {
                LVITEMW sub{};
                sub.mask = LVIF_TEXT;
                sub.iItem = (int)i;
                sub.iSubItem = (int)s;
                std::wstring wsub = win32::utf8_to_wide(lv->items_[i].columns[s]);
                sub.pszText = (LPWSTR)wsub.c_str();
                SendMessageW(hwnd, LVM_SETITEM, 0, (LPARAM)&sub);
            }
        }
    } else if (auto* tv = dynamic_cast<TreeView*>(&widget)) {
        hwnd = win32::make_treeview(impl_->hwnd, id);
        std::unordered_map<int, HTREEITEM> handle_by_id;
        // Insert root-level nodes first, then children, respecting parent order.
        for (size_t pass = 0; pass < 2; ++pass) {
            for (const auto& node : tv->nodes_) {
                if ((pass == 0) != (node.parent_id == -1)) continue;
                TVINSERTSTRUCTW ins{};
                ins.hParent = node.parent_id == -1 ? nullptr : handle_by_id[node.parent_id];
                ins.hInsertAfter = TVI_LAST;
                ins.item.mask = TVIF_TEXT | TVIF_PARAM;
                std::wstring wtext = win32::utf8_to_wide(node.text);
                ins.item.pszText = (LPWSTR)wtext.c_str();
                ins.item.lParam = node.id;
                HTREEITEM h = (HTREEITEM)SendMessageW(hwnd, TVM_INSERTITEM, 0, (LPARAM)&ins);
                handle_by_id[node.id] = h;
                if (node.expanded) {
                    SendMessageW(hwnd, TVM_EXPAND, (WPARAM)TVE_EXPAND, (LPARAM)h);
                }
            }
        }
    }

    widget.set_native_handle(hwnd);
    if (hwnd) {
        impl_->hwnd_map[hwnd] = &widget;
        impl_->id_map[widget.id()] = &widget;
        ::ShowWindow(hwnd, SW_SHOW);

        // Apply the widget's font (WM_SETFONT goes to the control itself).
        if (widget.font_handle()) {
            ::SendMessageW(hwnd, WM_SETFONT, (WPARAM)widget.font_handle(),
                           MAKELPARAM(TRUE, 0));
        }

        // Apply native visual theme to common controls where supported.
        if (dynamic_cast<ListView*>(&widget)) {
            ::SetWindowTheme(hwnd, L"Explorer", nullptr);
        } else if (dynamic_cast<TreeView*>(&widget)) {
            ::SetWindowTheme(hwnd, L"Explorer", nullptr);
        } else if (dynamic_cast<TabWidget*>(&widget) ||
                   dynamic_cast<ComboBox*>(&widget) ||
                   dynamic_cast<ProgressBar*>(&widget) ||
                   dynamic_cast<Slider*>(&widget)) {
            ::SetWindowTheme(hwnd, nullptr, nullptr);
        }
    }
}

void Window::create_window() {
    static const wchar_t* class_name = L"HydrogenWindow";
    WNDCLASSEXW wcx{};
    wcx.cbSize = sizeof(wcx);
    wcx.style = CS_HREDRAW | CS_VREDRAW;
    wcx.lpfnWndProc = hydrogen_wnd_proc;
    wcx.hInstance = impl_->instance;
    wcx.hCursor = LoadCursorW(nullptr, (LPCWSTR)32512);
    wcx.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcx.lpszClassName = class_name;

    // Register the window class. ERROR_CLASS_ALREADY_EXISTS is harmless
    // (a compatible class already exists); any other failure is fatal.
    if (!RegisterClassExW(&wcx)) {
        DWORD err = GetLastError();
        if (err != ERROR_CLASS_ALREADY_EXISTS) {
            log("Window class registration failed: " + std::to_string(err));
            return;
        }
    }

    DWORD style = WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN;
    if (!impl_->resizable) {
        style &= ~(WS_THICKFRAME | WS_MAXIMIZEBOX);
    }

    impl_->hwnd = CreateWindowW(class_name, win32::utf8_to_wide(impl_->title).c_str(),
                                style,
                                CW_USEDEFAULT, CW_USEDEFAULT,
                                impl_->width, impl_->height,
                                nullptr, nullptr, impl_->instance, this);

    if (!impl_->hwnd) {
        DWORD err = GetLastError();
        log("Window creation failed: " + std::to_string(err));
        return;
    }

    SetWindowLongPtrW(impl_->hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));
}

} // namespace hydrogen
