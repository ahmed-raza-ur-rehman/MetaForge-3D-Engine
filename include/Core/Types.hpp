#pragma once

#include <cstdint>
#include <cstddef>
#include <functional>
#include <memory>
#include <vector>
#include <array>
#include <string>
#include <unordered_map>
#include <optional>
#include <variant>
#include <any>

namespace MetaForge {

// Type aliases for clarity and portability
using u8  = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

using i8  = std::int8_t;
using i16 = std::int16_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

using f32 = float;
using f64 = double;

using byte = u8;

// Entity ID type
using EntityID = u32;
constexpr EntityID INVALID_ENTITY_ID = UINT32_MAX;

// Component type ID
using ComponentTypeID = u32;

// Smart pointer types
template<typename T>
using Unique = std::unique_ptr<T>;

template<typename T>
using Shared = std::shared_ptr<T>;

template<typename T>
using Weak = std::weak_ptr<T>;

// Function types
template<typename Ret, typename... Args>
using Callback = std::function<Ret(Args...)>;

// Hash utilities
struct StringHash {
    [[nodiscard]] static constexpr u32 hash(const char* str) noexcept {
        u32 hash = 5381;
        while (*str) {
            hash = ((hash << 5) + hash) + static_cast<u32>(*str);
            ++str;
        }
        return hash;
    }
};

} // namespace MetaForge
