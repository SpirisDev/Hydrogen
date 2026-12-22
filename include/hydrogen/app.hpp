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

#include <hydrogen/window.hpp>
#include <hydrogen/signal.hpp>
#include <string>
#include <vector>
#include <memory>

namespace hydrogen {

class App {
public:
    App();
    virtual ~App();

    App(const App&) = delete;
    App& operator=(const App&) = delete;
    App(App&&) = default;
    App& operator=(App&&) = default;

    int run(Window& main_window);

    void quit(int exit_code = 0);

    void set_name(const std::string& name);
    void set_version(const std::string& version);

    const std::string& name() const;
    const std::string& version() const;

    Window* main_window();

private:
    class Impl;
    std::unique_ptr<Impl> impl_;
    Window* main_window_ = nullptr;
};

} // namespace hydrogen


