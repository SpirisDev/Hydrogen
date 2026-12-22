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

#include <hydrogen/app.hpp>
#include <hydrogen/window.hpp>
#include <backends/win32/win32_backend.h>
#include <hydrogen/logging.hpp>
#include <windows.h>

namespace hydrogen {

class App::Impl {
public:
    HINSTANCE instance = nullptr;
    Window* main_window = nullptr;
    std::vector<Window*> windows;
    int exit_code = 0;
    bool quit_requested = false;
    std::string name = "Hydrogen Application";
    std::string version = "0.1.0";
};

App::App() : impl_(std::make_unique<Impl>()) {
    impl_->instance = GetModuleHandleW(nullptr);
    // Enable per-monitor DPI awareness (Windows 10+), with fallback.
    if (!SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2)) {
        SetProcessDPIAware();
    }
    win32::init_common_controls();
}

App::~App() = default;

int App::run(Window& main_window) {
    impl_->main_window = &main_window;
    impl_->windows.push_back(&main_window);
    main_window.set_app(this);

    log("Hydrogen application starting: " + impl_->name + " v" + impl_->version);

    main_window.show();

    MSG msg{};
    int result = 0;
    while ((result = GetMessageW(&msg, nullptr, 0, 0)) != 0) {
        if (result == -1) {
            DWORD err = GetLastError();
            log("Message loop error: " + std::to_string(err));
            impl_->exit_code = 1;
            break;
        }
        if (!IsDialogMessage(msg.hwnd, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    log("Hydrogen application exiting with code " +
        std::to_string(impl_->exit_code));
    return impl_->exit_code;
}

void App::quit(int exit_code) {
    impl_->exit_code = exit_code;
    impl_->quit_requested = true;
    PostQuitMessage(exit_code);
}

void App::set_name(const std::string& name) { impl_->name = name; }
void App::set_version(const std::string& version) { impl_->version = version; }

const std::string& App::name() const { return impl_->name; }
const std::string& App::version() const { return impl_->version; }

Window* App::main_window() { return impl_->main_window; }

} // namespace hydrogen
