#include "des.hpp"

namespace des
{
std::bitset<64> keyBits(const Key& key)
{
    std::bitset<64> bits{};
    for (unsigned char byte : key)
    {
        bits <<= 8;
        bits |= std::bitset<64>{byte};
    }
    return bits;
}

std::bitset<56> permuteKey(const std::bitset<64>& key)
{
    std::bitset<56> result{};
    for (std::size_t i{}; i < pc1.size(); ++i)
    {
        // bitset uses index 0 for the least significant (rightmost) bit.
        result[55 - i] = key[64 - pc1[i]]; 
    }
    return result;
}
}
