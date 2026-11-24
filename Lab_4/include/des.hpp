#pragma once

#include <array>
#include <bitset>
#include <cstddef>

namespace des
{
using Key = std::array<unsigned char, 8>;

// Positions are numbered from 1, starting with the most significant bit of K.
// Every eighth bit (the parity bit of each byte) is omitted.
inline constexpr std::array<std::size_t, 56> pc1{
    57, 49, 41, 33, 25, 17,  9,
     1, 58, 50, 42, 34, 26, 18,
    10,  2, 59, 51, 43, 35, 27,
    19, 11,  3, 60, 52, 44, 36,
    63, 55, 47, 39, 31, 23, 15,
     7, 62, 54, 46, 38, 30, 22,
    14,  6, 61, 53, 45, 37, 29,
    21, 13,  5, 28, 20, 12,  4
};

std::bitset<64> keyBits(const Key& key);
std::bitset<56> permuteKey(const std::bitset<64>& key);
}
