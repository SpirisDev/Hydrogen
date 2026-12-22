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
#include <vector>

namespace hydrogen {

class Window;

class TreeView : public Widget {
public:
    struct Node {
        int id = 0;
        std::string text;
        int parent_id = -1;
        bool expanded = false;
    };

    TreeView();
    ~TreeView() override;

    int add_node(const std::string& text, int parent_id = -1);
    void expand(int id);
    void collapse(int id);
    bool is_expanded(int id) const;
    int selected_id() const { return selected_id_; }
    void clear();

    void on_selection_changed(std::function<void(int)> cb);

private:
    friend class Window;
    std::vector<Node> nodes_;
    int selected_id_ = -1;
    std::function<void(int)> selection_handler_;
};

} // namespace hydrogen
