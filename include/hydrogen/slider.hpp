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
#include <functional>
#include <string>

namespace hydrogen {

class Window;

class Slider : public Widget {
public:
    Slider();
    ~Slider() override;

    void set_value(int value);
    int value() const;
    void set_range(int min, int max);
    void set_min(int min);
    void set_max(int max);
    int min() const { return min_; }
    int max() const { return max_; }

    void on_change(std::function<void(int)> cb);

private:
    friend class Window;
    int value_ = 0;
    int min_ = 0;
    int max_ = 100;
    std::function<void(int)> change_handler_;
};

} // namespace hydrogen
