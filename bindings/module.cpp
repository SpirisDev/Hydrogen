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

#include <pybind11/pybind11.h>
#include <pybind11/functional.h>
#include <pybind11/stl.h>

#include <hydrogen/hydrogen.hpp>

namespace py = pybind11;

// Helper to expose a read-write size/position pair as a tuple property.

PYBIND11_MODULE(_hydrogen_gui, m) {
    m.doc() = "Hydrogen native GUI framework core bindings";

    // ---------------- App ----------------
    py::class_<hydrogen::App>(m, "App")
        .def(py::init<>())
        .def("run", &hydrogen::App::run)
        .def("quit", &hydrogen::App::quit)
        .def("set_name", &hydrogen::App::set_name)
        .def("set_version", &hydrogen::App::set_version)
        .def_property_readonly("name", &hydrogen::App::name)
        .def_property_readonly("version", &hydrogen::App::version);

    // ---------------- Widget (base) ----------------
    py::enum_<hydrogen::Widget::SizePolicy>(m, "SizePolicy")
        .value("Fixed", hydrogen::Widget::SizePolicy::Fixed)
        .value("Minimum", hydrogen::Widget::SizePolicy::Minimum)
        .value("Preferred", hydrogen::Widget::SizePolicy::Preferred)
        .value("Expanding", hydrogen::Widget::SizePolicy::Expanding);

    py::class_<hydrogen::Widget>(m, "Widget")
        .def("show", &hydrogen::Widget::show)
        .def("hide", &hydrogen::Widget::hide)
        .def_property_readonly("visible", &hydrogen::Widget::is_visible)
        .def("enable", &hydrogen::Widget::enable)
        .def("disable", &hydrogen::Widget::disable)
        .def_property_readonly("enabled", &hydrogen::Widget::is_enabled)
        .def("set_size", &hydrogen::Widget::set_size)
        .def("set_position", &hydrogen::Widget::set_position)
        .def_property_readonly("size", [](hydrogen::Widget& w) {
            auto s = w.size(); return py::make_tuple(s.width, s.height);
        })
        .def_property_readonly("position", [](hydrogen::Widget& w) {
            auto p = w.position(); return py::make_tuple(p.x, p.y);
        })
        .def("set_tooltip", &hydrogen::Widget::set_tooltip)
        .def("native_handle", &hydrogen::Widget::native_handle)
        // --- Font ---
        .def("set_font", &hydrogen::Widget::set_font)
        .def("set_font_size", &hydrogen::Widget::set_font_size)
        .def_property_readonly("font_family", &hydrogen::Widget::font_family)
        .def_property_readonly("font_size", &hydrogen::Widget::font_size)
        // --- Colors ---
        .def("set_background_color", &hydrogen::Widget::set_background_color)
        .def("set_foreground_color", &hydrogen::Widget::set_foreground_color)
        .def_property_readonly("background_color", [](hydrogen::Widget& w) {
            int r = 0, g = 0, b = 0;
            w.background_color(r, g, b);
            return py::make_tuple(r, g, b);
        })
        .def_property_readonly("foreground_color", [](hydrogen::Widget& w) {
            int r = 0, g = 0, b = 0;
            w.foreground_color(r, g, b);
            return py::make_tuple(r, g, b);
        })
        // --- Layout hints ---
        .def("set_size_policy", &hydrogen::Widget::set_size_policy)
        .def_property_readonly("size_policy_horizontal",
                               &hydrogen::Widget::size_policy_horizontal)
        .def_property_readonly("size_policy_vertical",
                               &hydrogen::Widget::size_policy_vertical)
        .def("set_stretch", &hydrogen::Widget::set_stretch)
        .def_property_readonly("stretch", &hydrogen::Widget::stretch)
        .def("set_minimum_size", &hydrogen::Widget::set_minimum_size)
        .def("set_maximum_size", &hydrogen::Widget::set_maximum_size)
        .def_property_readonly("minimum_size", [](hydrogen::Widget& w) {
            auto s = w.minimum_size(); return py::make_tuple(s.width, s.height);
        })
        .def_property_readonly("maximum_size", [](hydrogen::Widget& w) {
            auto s = w.maximum_size(); return py::make_tuple(s.width, s.height);
        });

    // ---------------- Window ----------------
    py::class_<hydrogen::Window>(m, "Window")
        .def(py::init<std::string, int, int>())
        .def("show", &hydrogen::Window::show)
        .def("hide", &hydrogen::Window::hide)
        .def("close", &hydrogen::Window::close)
        .def("resize", &hydrogen::Window::resize)
        .def("set_title", &hydrogen::Window::set_title)
        .def("set_icon", &hydrogen::Window::set_icon)
        .def("set_layout", &hydrogen::Window::set_layout)
        // Keep the Python widget alive for as long as the window holds it.
        .def("add", &hydrogen::Window::add, py::keep_alive<1, 2>())
        .def("remove", &hydrogen::Window::remove)
        .def_property_readonly("visible", &hydrogen::Window::is_visible)
        .def_property_readonly("maximized", &hydrogen::Window::is_maximized)
        .def_property_readonly("minimized", &hydrogen::Window::is_minimized)
        .def("native_handle", &hydrogen::Window::native_handle)
        // Signals exposed as Python callback registration (keep callback alive).
        .def("on_close", [](hydrogen::Window& w, py::object cb) {
            w.on_close().connect([cb]() { cb(); });
        }, py::keep_alive<1, 2>())
        .def("on_resize", [](hydrogen::Window& w, py::object cb) {
            w.on_resize().connect([cb](int width, int height) {
                cb(width, height);
            });
        }, py::keep_alive<1, 2>());

    // ---------------- Button ----------------
    py::class_<hydrogen::Button, hydrogen::Widget>(m, "Button")
        .def(py::init<std::string>())
        .def("set_text", &hydrogen::Button::set_text)
        .def("text", &hydrogen::Button::text)
        .def("on_click", &hydrogen::Button::on_click);

    // ---------------- Label ----------------
    py::class_<hydrogen::Label, hydrogen::Widget>(m, "Label")
        .def(py::init<std::string>())
        .def("set_text", &hydrogen::Label::set_text)
        .def("text", &hydrogen::Label::text);

    // ---------------- TextInput ----------------
    py::enum_<hydrogen::TextInput::Mode>(m, "TextInputMode")
        .value("SingleLine", hydrogen::TextInput::Mode::SingleLine)
        .value("MultiLine", hydrogen::TextInput::Mode::MultiLine)
        .value("Password", hydrogen::TextInput::Mode::Password);

    py::class_<hydrogen::TextInput, hydrogen::Widget>(m, "TextInput")
        .def(py::init<>())
        .def("set_text", &hydrogen::TextInput::set_text)
        .def("get_text", &hydrogen::TextInput::get_text)
        .def("set_placeholder", &hydrogen::TextInput::set_placeholder)
        .def("set_read_only", &hydrogen::TextInput::set_read_only)
        .def("set_mode", &hydrogen::TextInput::set_mode)
        .def("on_change", &hydrogen::TextInput::on_change);

    // ---------------- Checkbox ----------------
    py::class_<hydrogen::Checkbox, hydrogen::Widget>(m, "Checkbox")
        .def(py::init<std::string>())
        .def("set_text", &hydrogen::Checkbox::set_text)
        .def("text", &hydrogen::Checkbox::text)
        .def("set_checked", &hydrogen::Checkbox::set_checked)
        .def("is_checked", &hydrogen::Checkbox::is_checked)
        .def("on_change", &hydrogen::Checkbox::on_change);

    // ---------------- ComboBox ----------------
    py::class_<hydrogen::ComboBox, hydrogen::Widget>(m, "ComboBox")
        .def(py::init<>())
        .def("add_item",
             static_cast<void (hydrogen::ComboBox::*)(const std::string&)>(
                 &hydrogen::ComboBox::add_item))
        .def("clear_items", &hydrogen::ComboBox::clear_items)
        .def("item_count", &hydrogen::ComboBox::item_count)
        .def("set_selected", &hydrogen::ComboBox::set_selected)
        .def("selected_index", &hydrogen::ComboBox::selected_index)
        .def("on_change", &hydrogen::ComboBox::on_change);

    // ---------------- ProgressBar ----------------
    py::class_<hydrogen::ProgressBar, hydrogen::Widget>(m, "ProgressBar")
        .def(py::init<>())
        .def("set_value", &hydrogen::ProgressBar::set_value)
        .def("value", &hydrogen::ProgressBar::value)
        .def("set_range", &hydrogen::ProgressBar::set_range)
        .def("set_min", &hydrogen::ProgressBar::set_min)
        .def("set_max", &hydrogen::ProgressBar::set_max);

    // ---------------- Slider ----------------
    py::class_<hydrogen::Slider, hydrogen::Widget>(m, "Slider")
        .def(py::init<>())
        .def("set_value", &hydrogen::Slider::set_value)
        .def("value", &hydrogen::Slider::value)
        .def("set_range", &hydrogen::Slider::set_range)
        .def("set_min", &hydrogen::Slider::set_min)
        .def("set_max", &hydrogen::Slider::set_max)
        .def("on_change", &hydrogen::Slider::on_change);

    // ---------------- TabWidget ----------------
    py::class_<hydrogen::TabWidget, hydrogen::Widget>(m, "TabWidget")
        .def(py::init<>())
        .def("add_tab", &hydrogen::TabWidget::add_tab)
        .def("set_current", &hydrogen::TabWidget::set_current)
        .def("current", &hydrogen::TabWidget::current)
        .def("tab_count", &hydrogen::TabWidget::tab_count)
        .def("on_change", &hydrogen::TabWidget::on_change);

    // ---------------- Layouts ----------------
    py::class_<hydrogen::Layout>(m, "Layout")
        .def("add", &hydrogen::Layout::add)
        .def("remove", &hydrogen::Layout::remove)
        .def("set_spacing", &hydrogen::Layout::set_spacing)
        .def("set_margins", &hydrogen::Layout::set_margins)
        .def("set_padding", &hydrogen::Layout::set_padding);

    py::class_<hydrogen::VerticalLayout, hydrogen::Layout>(m, "VerticalLayout")
        .def(py::init<>());
    py::class_<hydrogen::HorizontalLayout, hydrogen::Layout>(m, "HorizontalLayout")
        .def(py::init<>());

    // ---------------- Menus ----------------
    py::class_<hydrogen::Menu>(m, "Menu")
        .def(py::init<std::string>())
        .def("add_item", &hydrogen::Menu::add_item)
        .def("add_separator", &hydrogen::Menu::add_separator)
        .def("title", &hydrogen::Menu::title);

    py::class_<hydrogen::MenuBar>(m, "MenuBar")
        .def(py::init<>())
        .def("add", &hydrogen::MenuBar::add);

    // ---------------- Dialogs ----------------
    py::class_<hydrogen::MessageBox>(m, "MessageBox")
        .def_static("show", &hydrogen::MessageBox::show)
        .def_static("show_error", &hydrogen::MessageBox::show_error)
        .def_static("show_warning", &hydrogen::MessageBox::show_warning)
        .def_static("show_info", &hydrogen::MessageBox::show_info);

    py::class_<hydrogen::FileDialog>(m, "FileDialog")
        .def_static("open_file",
                    static_cast<std::string (*)(const std::string&)>(
                        &hydrogen::FileDialog::open_file),
                    py::arg("filter") = std::string())
        .def_static("save_file",
                    static_cast<std::string (*)(const std::string&)>(
                        &hydrogen::FileDialog::save_file),
                    py::arg("filter") = std::string());

    py::class_<hydrogen::DirectoryDialog>(m, "DirectoryDialog")
        .def_static("select_directory", &hydrogen::DirectoryDialog::select_directory);

    py::class_<hydrogen::ColorDialog>(m, "ColorDialog")
        .def_static("select_color", &hydrogen::ColorDialog::select_color);

    py::class_<hydrogen::AboutDialog>(m, "AboutDialog")
        .def_static("show", &hydrogen::AboutDialog::show);

    // ---------------- Logging ----------------
    m.def("log", [](const std::string& msg) { hydrogen::log(msg); });
    m.def("set_log_level", &hydrogen::set_log_level);

    m.attr("__version__") = "0.1.0";
}
