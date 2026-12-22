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
#include <memory>

namespace hydrogen {

class Layout {
public:
    virtual ~Layout() = default;

    void add(Widget& widget);
    void remove(Widget& widget);
    void arrange(Window& window);

    void set_spacing(int spacing);
    void set_margins(int left, int top, int right, int bottom);
    void set_padding(int padding);

    int spacing() const;
    int margin_left() const;
    int margin_top() const;
    int margin_right() const;
    int margin_bottom() const;
    int padding() const;

protected:
    virtual void do_arrange(Window& window) = 0;

    std::vector<Widget*> widgets_;
    int spacing_ = 6;
    int margin_left_ = 9;
    int margin_top_ = 9;
    int margin_right_ = 9;
    int margin_bottom_ = 9;
    int padding_ = 0;
};

class VerticalLayout : public Layout {
protected:
    void do_arrange(Window& window) override;
};

class HorizontalLayout : public Layout {
protected:
    void do_arrange(Window& window) override;
};

} // namespace hydrogen


