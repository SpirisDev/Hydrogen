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

#include <algorithm>
#include <atomic>
#include <functional>
#include <memory>
#include <vector>

namespace hydrogen {

class Connection {
public:
    Connection() = default;
    explicit Connection(std::shared_ptr<std::atomic<bool>> alive)
        : alive_(std::move(alive)) {}

    bool connected() const {
        return alive_ != nullptr && alive_->load(std::memory_order_acquire);
    }

    void disconnect() {
        if (alive_) {
            alive_->store(false, std::memory_order_release);
        }
    }

private:
    std::shared_ptr<std::atomic<bool>> alive_;
};

template <typename... Args>
class Signal {
public:
    using Slot = std::function<void(Args...)>;

    Connection connect(Slot slot) {
        auto alive = std::make_shared<std::atomic<bool>>(true);
        slots_.emplace_back(SlotEntry{alive, std::move(slot)});
        return Connection(alive);
    }

    void emit(Args... args) {
        // Snapshot the slots so callbacks may safely connect/disconnect
        // (or destroy their own connection) during emission.
        std::vector<SlotEntry> snapshot = slots_;
        for (auto& entry : snapshot) {
            if (entry.alive->load(std::memory_order_acquire)) {
                entry.slot(args...);
            }
        }
        // Drop any slots that were disconnected during emission.
        slots_.erase(
            std::remove_if(slots_.begin(), slots_.end(),
                [](const SlotEntry& e) {
                    return !e.alive->load(std::memory_order_acquire);
                }),
            slots_.end());
    }

    void disconnect_all() {
        for (auto& entry : slots_) {
            entry.alive->store(false, std::memory_order_release);
        }
        slots_.clear();
    }

private:
    struct SlotEntry {
        std::shared_ptr<std::atomic<bool>> alive;
        Slot slot;
    };

    std::vector<SlotEntry> slots_;
};

} // namespace hydrogen


