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
#include <string>
#include <vector>
#include <memory>

namespace hydrogen {

class MenuItem {
public:
    MenuItem(const std::string& text, std::function<void()> action);
    MenuItem(bool separator);
    ~MenuItem();

    const std::string& text() const;
    bool enabled() const;
    void set_enabled(bool enabled);
    bool checked() const;
    void set_checked(bool checked);
    bool is_separator() const;

    void activate();

private:
    friend class Menu;
    std::string text_;
    std::function<void()> action_;
    bool enabled_ = true;
    bool checked_ = false;
    bool separator_ = false;
};

class Menu {
public:
    Menu();
    explicit Menu(const std::string& title);
    ~Menu();

    const std::string& title() const;

    MenuItem& add_item(const std::string& text, std::function<void()> action);
    MenuItem& add_separator();
    Menu& add_submenu(Menu& submenu);

    int item_count() const;
    MenuItem& item(int index);

private:
    std::string title_;
    struct Entry {
        bool is_submenu = false;
        std::unique_ptr<MenuItem> item;
        Menu* submenu = nullptr;
    };
    std::vector<Entry> entries_;
};

class MenuBar {
public:
    MenuBar();
    ~MenuBar();

    void add(Menu& menu);
    int menu_count() const;
    Menu& menu(int index);

private:
    std::vector<Menu*> menus_;
};

} // namespace hydrogen


