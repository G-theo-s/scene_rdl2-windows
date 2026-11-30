// Copyright 2026 theo-s | Gramoria
// SPDX-License-Identifier: Apache-2.0
// std::hash<std::string> is implementation-defined (libstdc++: MurmurHash64A-style _Hash_bytes,
// MSVC: FNV-1a), and MoonRay derives things that must not depend on the compiler from it: a light's
// sampling sequence seed (pbr Scene), instancer object names (hdMoonray), per-curve random scatter
// tags (moonshine_usd). With the platform hash a Windows render samples differently from a Linux
// render of the same scene - frames from a mixed farm would not match.
// portableStringHash() is libstdc++'s 64-bit _Hash_bytes with std::hash's seed, written out: the
// same value on every platform, equal to std::hash<std::string> on Linux (so Linux output is
// unchanged).
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

namespace scene_rdl2 {
namespace util {

inline std::size_t
portableStringHash(const std::string& s)
{
    constexpr std::uint64_t mul = (std::uint64_t(0xc6a4a793UL) << 32) + std::uint64_t(0x5bd1e995UL);
    constexpr std::uint64_t seed = 0xc70f6907UL;
    const auto shiftMix = [](std::uint64_t v) { return v ^ (v >> 47); };

    const char* const buf = s.data();
    const std::size_t len = s.size();
    const char* const end = buf + (len & ~std::size_t(0x7));
    std::uint64_t hash = seed ^ (std::uint64_t(len) * mul);
    for (const char* p = buf; p != end; p += 8) {
        std::uint64_t word;
        std::memcpy(&word, p, sizeof(word));  // little-endian load, as libstdc++ on x86-64
        hash ^= shiftMix(word * mul) * mul;
        hash *= mul;
    }
    if ((len & 0x7) != 0) {
        std::uint64_t tail = 0;
        for (int n = int(len & 0x7) - 1; n >= 0; --n) {
            tail = (tail << 8) + static_cast<unsigned char>(end[n]);
        }
        hash ^= tail;
        hash *= mul;
    }
    hash = shiftMix(hash) * mul;
    return std::size_t(shiftMix(hash));
}

} // namespace util
} // namespace scene_rdl2
