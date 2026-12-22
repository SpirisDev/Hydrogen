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

#include <hydrogen/layout.hpp>
#include <hydrogen/window.hpp>
#include <algorithm>
#include <numeric>

namespace hydrogen {

void Layout::add(Widget& widget) { widgets_.push_back(&widget); }
void Layout::remove(Widget& widget) {
    auto it = std::find(widgets_.begin(), widgets_.end(), &widget);
    if (it != widgets_.end()) widgets_.erase(it);
}

void Layout::arrange(Window& window) {
    int used = 0;
    for (Widget* w : widgets_) {
        if (!w->is_visible()) continue;
        used++;
    }
    if (used == 0) return;
    do_arrange(window);
}

void Layout::set_spacing(int spacing) { spacing_ = spacing; }
void Layout::set_margins(int left, int top, int right, int bottom) {
    margin_left_ = left;
    margin_top_ = top;
    margin_right_ = right;
    margin_bottom_ = bottom;
}
void Layout::set_padding(int padding) { padding_ = padding; }

int Layout::spacing() const { return spacing_; }
int Layout::margin_left() const { return margin_left_; }
int Layout::margin_top() const { return margin_top_; }
int Layout::margin_right() const { return margin_right_; }
int Layout::margin_bottom() const { return margin_bottom_; }
int Layout::padding() const { return padding_; }

static int clamp_size(int value, int min_v, int max_v) {
    if (max_v > 0 && value > max_v) return max_v;
    if (min_v > 0 && value < min_v) return min_v;
    return value;
}

// Sum stretch of all expanding widgets in the list.
static int total_stretch(const std::vector<Widget*>& widgets) {
    int total = 0;
    for (Widget* w : widgets) {
        if (!w->is_visible()) continue;
        if (w->size_policy_horizontal() == Widget::SizePolicy::Expanding ||
            w->size_policy_vertical() == Widget::SizePolicy::Expanding) {
            total += std::max(1, w->stretch());
        }
    }
    return total;
}

void VerticalLayout::do_arrange(Window& window) {
    RECT rect;
    GetClientRect(static_cast<HWND>(window.native_handle()), &rect);
    int avail_w = rect.right - rect.left - margin_left_ - margin_right_;
    int avail_h = rect.bottom - rect.top - margin_top_ - margin_bottom_;

    // Collect visible widgets.
    std::vector<Widget*> vis;
    for (Widget* w : widgets_) {
        if (w->is_visible()) vis.push_back(w);
    }
    if (vis.empty()) return;

    int fixed_h = 0;
    int expand_count = 0;
    for (Widget* w : vis) {
        Size s = w->size();
        int desired_h = clamp_size(s.height, w->minimum_size().height,
                                   w->maximum_size().height);
        if (w->size_policy_vertical() == Widget::SizePolicy::Expanding) {
            expand_count++;
        } else {
            fixed_h += desired_h + spacing_;
        }
    }
    fixed_h = std::max(0, fixed_h - spacing_); // remove trailing spacing

    int remaining_h = avail_h - fixed_h;
    if (remaining_h < 0) remaining_h = 0;

    int stretch_total = total_stretch(vis);
    int y = margin_top_;
    for (Widget* w : vis) {
        Size s = w->size();
        int desired_w = clamp_size(s.width, w->minimum_size().width,
                                   w->maximum_size().width);
        int desired_h = clamp_size(s.height, w->minimum_size().height,
                                   w->maximum_size().height);

        int w_width = desired_w;
        int w_height = desired_h;

        if (w->size_policy_vertical() == Widget::SizePolicy::Expanding &&
            stretch_total > 0) {
            // Proportional share of remaining height by stretch.
            int share = (remaining_h * std::max(1, w->stretch())) / stretch_total;
            w_height = std::max(w_height, share);
        } else if (expand_count > 0 && stretch_total == 0) {
            // Even share if expanding but no explicit stretch.
            int share = remaining_h / expand_count;
            w_height = std::max(w_height, share);
        }
        if (w->size_policy_horizontal() == Widget::SizePolicy::Expanding) {
            w_width = avail_w;
        }

        w_width = clamp_size(w_width, w->minimum_size().width,
                             w->maximum_size().width);
        w_height = clamp_size(w_height, w->minimum_size().height,
                              w->maximum_size().height);

        w->set_size(w_width, w_height);
        w->set_position(margin_left_, y);
        HWND wh = static_cast<HWND>(w->native_handle());
        if (wh) {
            ::SetWindowPos(wh, nullptr, margin_left_, y, w_width, w_height,
                           SWP_NOZORDER | SWP_NOACTIVATE);
        }
        y += w_height + spacing_;
    }
}

void HorizontalLayout::do_arrange(Window& window) {
    RECT rect;
    GetClientRect(static_cast<HWND>(window.native_handle()), &rect);
    int avail_w = rect.right - rect.left - margin_left_ - margin_right_;
    int avail_h = rect.bottom - rect.top - margin_top_ - margin_bottom_;

    std::vector<Widget*> vis;
    for (Widget* w : widgets_) {
        if (w->is_visible()) vis.push_back(w);
    }
    if (vis.empty()) return;

    int fixed_w = 0;
    int expand_count = 0;
    for (Widget* w : vis) {
        Size s = w->size();
        int desired_w = clamp_size(s.width, w->minimum_size().width,
                                   w->maximum_size().width);
        if (w->size_policy_horizontal() == Widget::SizePolicy::Expanding) {
            expand_count++;
        } else {
            fixed_w += desired_w + spacing_;
        }
    }
    fixed_w = std::max(0, fixed_w - spacing_);

    int remaining_w = avail_w - fixed_w;
    if (remaining_w < 0) remaining_w = 0;

    int stretch_total = total_stretch(vis);
    int x = margin_left_;
    for (Widget* w : vis) {
        Size s = w->size();
        int desired_w = clamp_size(s.width, w->minimum_size().width,
                                   w->maximum_size().width);
        int desired_h = clamp_size(s.height, w->minimum_size().height,
                                   w->maximum_size().height);

        int w_width = desired_w;
        int w_height = desired_h;

        if (w->size_policy_horizontal() == Widget::SizePolicy::Expanding &&
            stretch_total > 0) {
            int share = (remaining_w * std::max(1, w->stretch())) / stretch_total;
            w_width = std::max(w_width, share);
        } else if (expand_count > 0 && stretch_total == 0) {
            int share = remaining_w / expand_count;
            w_width = std::max(w_width, share);
        }
        if (w->size_policy_vertical() == Widget::SizePolicy::Expanding) {
            w_height = avail_h;
        }

        w_width = clamp_size(w_width, w->minimum_size().width,
                             w->maximum_size().width);
        w_height = clamp_size(w_height, w->minimum_size().height,
                              w->maximum_size().height);

        w->set_size(w_width, w_height);
        w->set_position(x, margin_top_);
        HWND wh = static_cast<HWND>(w->native_handle());
        if (wh) {
            ::SetWindowPos(wh, nullptr, x, margin_top_, w_width, w_height,
                           SWP_NOZORDER | SWP_NOACTIVATE);
        }
        x += w_width + spacing_;
    }
}

} // namespace hydrogen




