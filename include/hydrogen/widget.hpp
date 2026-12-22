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

#include <hydrogen/signal.hpp>
#include <hydrogen/event.hpp>
#include <cstdint>
#include <string>
#include <memory>
#include <windows.h>

namespace hydrogen {

class Window;

class Widget {
public:
    enum class SizePolicy {
        Fixed,
        Minimum,
        Preferred,
        Expanding,
    };

    Widget();
    virtual ~Widget();

    Widget(const Widget&) = delete;
    Widget& operator=(const Widget&) = delete;
    Widget(Widget&&) = default;
    Widget& operator=(Widget&&) = default;

    void show();
    void hide();
    bool is_visible() const;

    void enable();
    void disable();
    bool is_enabled() const;

    virtual void set_size(int width, int height);
    void set_position(int x, int y);
    Size size() const;
    Point position() const;

    void set_tooltip(const std::string& text);
    const std::string& tooltip() const;

    Window* parent() const;
    void set_parent(Window* parent);

    int id() const;
    void set_id(int id);

    void* native_handle() const;
    void set_native_handle(void* handle);

    // --- Font ---
    void set_font(const std::string& family, int size_pt);
    void set_font_size(int size_pt);
    std::string font_family() const;
    int font_size() const;

    // --- Colors ---
    void set_background_color(int r, int g, int b);
    void set_foreground_color(int r, int g, int b);
    void background_color(int& r, int& g, int& b) const;
    void foreground_color(int& r, int& g, int& b) const;

    // --- Layout hints ---
    void set_size_policy(SizePolicy horizontal, SizePolicy vertical);
    SizePolicy size_policy_horizontal() const;
    SizePolicy size_policy_vertical() const;
    void set_stretch(int stretch);
    int stretch() const;
    void set_minimum_size(int width, int height);
    void set_maximum_size(int width, int height);
    Size minimum_size() const;
    Size maximum_size() const;

    // Used by the Win32 backend to render backgrounds.
    HBRUSH background_brush() const;
    bool has_background_color() const;

    // Font handle (HFONT) used by the Win32 backend.
    void* font_handle() const;

private:
    friend class Window;
    class Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace hydrogen


