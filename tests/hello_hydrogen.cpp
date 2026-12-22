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
#include <iostream>

int main() {
    hydrogen::App app;
    app.set_name("Hydrogen Demo");
    app.set_version("0.1.0");

    hydrogen::log("Starting Hydrogen demo application");

    hydrogen::Window window("Hydrogen Demo", 800, 600);

    hydrogen::Label label("Welcome to Hydrogen");
    window.add(label);

    hydrogen::Button button("Click Me");
    button.on_click([] {
        hydrogen::MessageBox::show("Hydrogen", "Hello from Hydrogen!");
        hydrogen::log("Button clicked");
    });
    window.add(button);

    hydrogen::Checkbox checkbox("Enable Optimization");
    checkbox.on_change([](bool checked) {
        hydrogen::log("Checkbox toggled: " + std::string(checked ? "checked" : "unchecked"));
    });
    window.add(checkbox);

    hydrogen::TextInput input;
    input.set_text("Type here...");
    input.on_change([](const std::string& text) {
        hydrogen::log("Text changed: " + text);
    });
    window.add(input);

    hydrogen::ComboBox combo;
    combo.add_item("Debug");
    combo.add_item("Release");
    combo.on_change([](int index) {
        hydrogen::log("Combo selected index: " + std::to_string(index));
    });
    window.add(combo);

    hydrogen::ProgressBar progress;
    progress.set_value(50);
    window.add(progress);

    hydrogen::Slider slider;
    slider.set_value(30);
    window.add(slider);

    return app.run(window);
}


