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

#include <hydrogen/progress_bar.hpp>
#include <backends/win32/win32_backend.h>

namespace hydrogen {

ProgressBar::ProgressBar() = default;

ProgressBar::~ProgressBar() = default;

void ProgressBar::set_value(int value) {
    value_ = value;
    if (void* nh = native_handle()) {
        SendMessageW(static_cast<HWND>(nh), PBM_SETRANGE, 0,
                     MAKELPARAM(min_, max_));
        SendMessageW(static_cast<HWND>(nh), PBM_SETPOS, (WPARAM)value_, 0);
    }
}

int ProgressBar::value() const { return value_; }

void ProgressBar::set_range(int min, int max) {
    min_ = min;
    max_ = max;
    if (void* nh = native_handle()) {
        SendMessageW(static_cast<HWND>(nh), PBM_SETRANGE, 0,
                     MAKELPARAM(min_, max_));
    }
}

void ProgressBar::set_min(int min) { min_ = min; set_range(min_, max_); }
void ProgressBar::set_max(int max) { max_ = max; set_range(min_, max_); }


} // namespace hydrogen




