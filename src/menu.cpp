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

#include <hydrogen/menu.hpp>
#include <windows.h>

namespace hydrogen {

MenuItem::MenuItem(const std::string& text, std::function<void()> action)
    : text_(text), action_(std::move(action)) {}

MenuItem::MenuItem(bool separator) : separator_(separator) {}

MenuItem::~MenuItem() = default;

const std::string& MenuItem::text() const { return text_; }
bool MenuItem::enabled() const { return enabled_; }
void MenuItem::set_enabled(bool enabled) { enabled_ = enabled; }
bool MenuItem::checked() const { return checked_; }
void MenuItem::set_checked(bool checked) { checked_ = checked; }
bool MenuItem::is_separator() const { return separator_; }

void MenuItem::activate() {
    if (action_) action_();
}

Menu::Menu() = default;

Menu::Menu(const std::string& title) : title_(title) {}

Menu::~Menu() = default;

const std::string& Menu::title() const { return title_; }

MenuItem& Menu::add_item(const std::string& text, std::function<void()> action) {
    entries_.push_back(Menu::Entry{false, std::make_unique<MenuItem>(text, std::move(action)), nullptr});
    return *entries_.back().item;
}

MenuItem& Menu::add_separator() {
    entries_.push_back(Menu::Entry{true, std::make_unique<MenuItem>(true), nullptr});
    return *entries_.back().item;
}

Menu& Menu::add_submenu(Menu& submenu) {
    entries_.push_back(Menu::Entry{true, nullptr, &submenu});
    return *this;
}

int Menu::item_count() const { return (int)entries_.size(); }

MenuItem& Menu::item(int index) {
    return *entries_[(size_t)index].item;
}

MenuBar::MenuBar() = default;

MenuBar::~MenuBar() = default;

void MenuBar::add(Menu& menu) { menus_.push_back(&menu); }
int MenuBar::menu_count() const { return (int)menus_.size(); }
Menu& MenuBar::menu(int index) { return *menus_[(size_t)index]; }

} // namespace hydrogen




