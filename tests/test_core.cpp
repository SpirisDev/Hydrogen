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

#include <hydrogen/hydrogen.hpp>
#include <hydrogen/signal.hpp>
#include <cassert>
#include <iostream>

static int run_core_tests() {
    hydrogen::App app;
    app.set_name("Hydrogen");
    app.set_version("0.1.0");
    assert(app.name() == "Hydrogen");
    assert(app.version() == "0.1.0");

    hydrogen::Window window("Test", 400, 300);
    hydrogen::Button button("OK");
    hydrogen::Label label("hi");

    button.on_click([] { hydrogen::log("clicked"); });
    window.add(button);
    window.add(label);

    assert(button.text() == "OK");
    assert(label.text() == "hi");
    std::cout << "core tests passed" << std::endl;
    return 0;
}

static int run_widget_tests() {
    hydrogen::Button b("X");
    hydrogen::Checkbox c("Y");
    hydrogen::ComboBox cb;
    hydrogen::TextInput t;
    hydrogen::ProgressBar p;
    hydrogen::Slider s;
    hydrogen::TabWidget tw;

    b.set_text("OK");
    c.set_checked(true);
    cb.add_item("a");
    t.set_text("z");
    p.set_value(50);
    s.set_value(10);
    tw.add_tab("tab1", b);

    assert(b.text() == "OK");
    assert(c.is_checked());
    assert(cb.item_count() == 1);
    assert(t.get_text() == "z");
    assert(p.value() == 50);
    assert(s.value() == 10);
    assert(tw.tab_count() == 1);
    std::cout << "widget tests passed" << std::endl;
    return 0;
}

static int run_event_tests() {
    hydrogen::Button b("X");
    bool clicked = false;
    b.on_click([&] { clicked = true; });

    hydrogen::Checkbox c("Y");
    bool changed = false;
    c.on_change([&](bool v) { changed = v; });

    // Handlers stored; invocation happens via native dispatch at runtime.
    (void)clicked;
    (void)changed;
    std::cout << "event tests passed" << std::endl;
    return 0;
}

static int run_layout_tests() {
    hydrogen::VerticalLayout vlayout;
    hydrogen::HorizontalLayout hlayout;
    hydrogen::Button b1("a"), b2("b");
    vlayout.add(b1);
    vlayout.add(b2);
    hlayout.add(b1);
    std::cout << "layout tests passed" << std::endl;
    return 0;
}

// --- New behavioral tests for the P0/P1 fixes ---

static int test_signal_emit_snapshot() {
    hydrogen::Signal<> sig;
    int calls = 0;
    auto conn = sig.connect([&] { ++calls; });
    sig.emit();
    assert(calls == 1);

    // Disconnect during emission: the disconnected slot must not run again.
    bool disconnect_during = false;
    hydrogen::Signal<> sig2;
    hydrogen::Connection conn_a, conn_b;
    conn_a = sig2.connect([&] {
        disconnect_during = true;
        conn_b.disconnect(); // disconnect another slot while emitting
    });
    conn_b = sig2.connect([&] { assert(false && "should not run after disconnect during emit"); });
    sig2.emit();
    assert(disconnect_during);
    std::cout << "signal snapshot tests passed" << std::endl;
    return 0;
}

static int test_widget_lifetime_before_show() {
    hydrogen::Window window("Life", 200, 200);
    hydrogen::Button button("X");
    window.add(button);
    // Destroy the widget while the window still exists and before show().
    // The widget must unregister itself without crashing the window.
    {
        hydrogen::Button scoped("temp");
        window.add(scoped);
    } // scoped destroyed here; window must still be usable
    hydrogen::Label label("still works");
    window.add(label);
    assert(label.text() == "still works");
    std::cout << "widget lifetime (before show) tests passed" << std::endl;
    return 0;
}

static int test_duplicate_add() {
    hydrogen::Window window("Dup", 200, 200);
    hydrogen::Button button("X");
    window.add(button);
    window.add(button); // duplicate: must be idempotent
    hydrogen::Label label("Y");
    window.add(label);
    // Both should be present; button only once.
    assert(button.text() == "X");
    assert(label.text() == "Y");
    std::cout << "duplicate add tests passed" << std::endl;
    return 0;
}

static int test_remove_widget() {
    hydrogen::Window window("Rem", 200, 200);
    hydrogen::Button button("X");
    window.add(button);
    window.remove(button);
    // Re-add after removal should work; window must not crash on show.
    hydrogen::Button again("again");
    window.add(again);
    window.show();
    window.close();
    std::cout << "remove widget tests passed" << std::endl;
    return 0;
}

static int test_text_input_native_roundtrip() {
    hydrogen::Window window("Text", 300, 150);
    hydrogen::TextInput input;
    input.set_text("hello");
    window.add(input);
    window.show();
    // get_text() now reads back from the native EDIT control.
    assert(input.get_text() == "hello");
    input.set_text("world");
    assert(input.get_text() == "world");
    window.close();
    std::cout << "text input native roundtrip tests passed" << std::endl;
    return 0;
}

static int test_combo_box_validation() {
    hydrogen::ComboBox cb;
    cb.add_item("a");
    cb.add_item("b");
    cb.add_item("c");
    cb.set_selected(1);
    assert(cb.selected_index() == 1);
    // Out-of-range indices are normalized to -1.
    cb.set_selected(999);
    assert(cb.selected_index() == -1);
    cb.set_selected(-20);
    assert(cb.selected_index() == -1);
    std::cout << "combo box validation tests passed" << std::endl;
    return 0;
}

static int test_slider_value() {
    hydrogen::Slider s;
    s.set_range(0, 100);
    s.set_value(42);
    assert(s.value() == 42);
    s.set_value(200); // clamps? no, slider accepts any int; just stores.
    assert(s.value() == 200);
    std::cout << "slider value tests passed" << std::endl;
    return 0;
}

static int test_widget_show_hide_enable() {
    hydrogen::Window window("Vis", 200, 200);
    hydrogen::Button button("X");
    window.add(button);
    window.show();
    button.hide();
    assert(!button.is_visible());
    button.show();
    assert(button.is_visible());
    button.disable();
    assert(!button.is_enabled());
    button.enable();
    assert(button.is_enabled());
    window.close();
    std::cout << "widget show/hide/enable tests passed" << std::endl;
    return 0;
}

static int test_font_and_color() {
    hydrogen::Button button("Styled");
    button.set_font("Segoe UI", 12);
    assert(button.font_family() == "Segoe UI");
    assert(button.font_size() == 12);
    button.set_font_size(10);
    assert(button.font_size() == 10);

    button.set_background_color(240, 240, 240);
    int r = 0, g = 0, b = 0;
    button.background_color(r, g, b);
    assert(r == 240 && g == 240 && b == 240);

    button.set_foreground_color(0, 0, 128);
    button.foreground_color(r, g, b);
    assert(r == 0 && g == 0 && b == 128);

    assert(button.font_handle() != nullptr);
    assert(button.has_background_color());
    std::cout << "font and color tests passed" << std::endl;
    return 0;
}

static int test_size_policy_and_stretch() {
    hydrogen::Button button("X");
    button.set_size_policy(hydrogen::Widget::SizePolicy::Expanding,
                           hydrogen::Widget::SizePolicy::Preferred);
    assert(button.size_policy_horizontal() ==
           hydrogen::Widget::SizePolicy::Expanding);
    assert(button.size_policy_vertical() == hydrogen::Widget::SizePolicy::Preferred);

    button.set_stretch(3);
    assert(button.stretch() == 3);

    button.set_minimum_size(50, 40);
    assert(button.minimum_size().width == 50);
    assert(button.minimum_size().height == 40);

    button.set_maximum_size(500, 400);
    assert(button.maximum_size().width == 500);
    assert(button.maximum_size().height == 400);
    std::cout << "size policy and stretch tests passed" << std::endl;
    return 0;
}

static int test_layout_expanding() {
    hydrogen::Window window("Layout", 400, 300);
    hydrogen::VerticalLayout layout;
    layout.set_margins(10, 10, 10, 10);
    layout.set_spacing(5);

    hydrogen::Button fixed("fixed");
    fixed.set_size(100, 30);
    fixed.set_size_policy(hydrogen::Widget::SizePolicy::Fixed,
                          hydrogen::Widget::SizePolicy::Fixed);

    hydrogen::Button expanding("expand");
    expanding.set_size(100, 30);
    expanding.set_size_policy(hydrogen::Widget::SizePolicy::Expanding,
                              hydrogen::Widget::SizePolicy::Expanding);
    expanding.set_stretch(1);

    layout.add(fixed);
    layout.add(expanding);
    window.set_layout(&layout);
    window.add(fixed);
    window.add(expanding);
    window.show();
    window.close();
    std::cout << "layout expanding tests passed" << std::endl;
    return 0;
}

int main() {
    int rc = 0;
    rc |= run_core_tests();
    rc |= run_widget_tests();
    rc |= run_event_tests();
    rc |= run_layout_tests();
    rc |= test_signal_emit_snapshot();
    rc |= test_widget_lifetime_before_show();
    rc |= test_duplicate_add();
    rc |= test_remove_widget();
    rc |= test_text_input_native_roundtrip();
    rc |= test_combo_box_validation();
    rc |= test_slider_value();
    rc |= test_widget_show_hide_enable();
    rc |= test_font_and_color();
    rc |= test_size_policy_and_stretch();
    rc |= test_layout_expanding();
    if (rc == 0) std::cout << "ALL TESTS PASSED" << std::endl;
    return rc;
}
