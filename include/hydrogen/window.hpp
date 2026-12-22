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

#include <hydrogen/widget.hpp>
#include <hydrogen/signal.hpp>
#include <hydrogen/event.hpp>
#include <windows.h>
#include <string>
#include <vector>
#include <memory>

namespace hydrogen {

class Layout;
class App;
class Widget;

class Window {
public:
    Window();
    Window(const std::string& title, int width, int height);
    virtual ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&) = default;
    Window& operator=(Window&&) = default;

    void show();
    void hide();
    void close();
    void resize(int width, int height);
    void set_title(const std::string& title);
    void set_icon(const std::string& icon_path);
    void set_layout(Layout* layout);

    void add(Widget& widget);
    void remove(Widget& widget);
    void recreate_control(Widget& widget);

    bool is_visible() const;
    bool is_maximized() const;
    bool is_minimized() const;

    // Native HWND access for advanced developers.
    void* native_handle() const;

    Signal<>& on_close();
    Signal<int, int>& on_resize();

    // Called by App to associate this window with the application.
    void set_app(App* app);

    // Window procedure dispatch (used by the Win32 backend).
    LRESULT handle_message(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

private:
    friend class Layout;
    friend class App;
    friend class Widget;
    class Impl;
    std::unique_ptr<Impl> impl_;
    std::vector<Widget*> widgets_;
    Layout* layout_ = nullptr;
    Signal<> close_signal_;
    Signal<int, int> resize_signal_;

    void layout_children();
    void register_widget(Widget& widget);
    void unregister_widget(Widget& widget);

    int next_id_ = 1000;
    void create_window();
    void create_native_control(Widget& widget);
};

} // namespace hydrogen


