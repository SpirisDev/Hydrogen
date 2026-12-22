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
#include <hydrogen/drawing.hpp>
#include <string>

namespace hydrogen {

class CustomWidget : public Widget {
public:
    CustomWidget();
    ~CustomWidget() override;

    virtual void draw(class Canvas& canvas);

    void set_size(int width, int height) override;
};

} // namespace hydrogen


