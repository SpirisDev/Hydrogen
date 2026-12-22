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

namespace hydrogen {

#define HYDROGEN_VERSION_MAJOR 0
#define HYDROGEN_VERSION_MINOR 1
#define HYDROGEN_VERSION_PATCH 0

inline constexpr int version_major = HYDROGEN_VERSION_MAJOR;
inline constexpr int version_minor = HYDROGEN_VERSION_MINOR;
inline constexpr int version_patch = HYDROGEN_VERSION_PATCH;

inline std::string version_string() {
    return std::to_string(version_major) + "." +
           std::to_string(version_minor) + "." +
           std::to_string(version_patch);
}

} // namespace hydrogen


