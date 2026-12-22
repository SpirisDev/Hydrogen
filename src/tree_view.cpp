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

#include <hydrogen/tree_view.hpp>
#include <backends/win32/win32_backend.h>

namespace hydrogen {

TreeView::TreeView() = default;

TreeView::~TreeView() = default;

int TreeView::add_node(const std::string& text, int parent_id) {
    Node node;
    node.text = text;
    node.parent_id = parent_id;
    node.id = (int)nodes_.size() + 1;
    nodes_.push_back(node);
    if (native_handle() && parent()) {
        parent()->recreate_control(*this);
    }
    return node.id;
}

void TreeView::expand(int id) {
    for (auto& n : nodes_) {
        if (n.id == id) n.expanded = true;
    }
}

void TreeView::collapse(int id) {
    for (auto& n : nodes_) {
        if (n.id == id) n.expanded = false;
    }
}

bool TreeView::is_expanded(int id) const {
    for (const auto& n : nodes_) {
        if (n.id == id) return n.expanded;
    }
    return false;
}

void TreeView::clear() {
    nodes_.clear();
    selected_id_ = -1;
    if (native_handle() && parent()) {
        parent()->recreate_control(*this);
    }
}

void TreeView::on_selection_changed(std::function<void(int)> cb) {
    selection_handler_ = std::move(cb);
}

} // namespace hydrogen
