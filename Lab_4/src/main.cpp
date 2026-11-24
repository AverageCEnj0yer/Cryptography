#include "des.hpp"

#include <iomanip>
#include <iostream>
#include <string>
#include <string_view>

int hexValue(char ch)
{
    if (ch >= '0' && ch <= '9')
        return ch - '0';
    if (ch >= 'A' && ch <= 'F')
        return ch - 'A' + 10;
    if (ch >= 'a' && ch <= 'f')
        return ch - 'a' + 10;
    return -1;
}

void printGrouped(std::string_view bits, std::size_t groupSize)
{
    for (std::size_t i{}; i < bits.size(); i += groupSize)
    {
        if (i != 0)
            std::cout << ' ';
        std::cout << bits.substr(i, groupSize);
    }
    std::cout << '\n';
}

int main()
{
    std::cout << "DES task 2.1: initial key permutation (PC-1)\n";

    std::string input{};
    while (true)
    {
        std::cout << "Enter the key (16 hexadecimal digits, e.g. 133457799BBCDFF1): ";
        if (!std::getline(std::cin, input))
            return 0;

        bool valid{input.size() == 16};
        for (char ch : input)
            valid = valid && hexValue(ch) >= 0;

        if (valid)
            break;
        std::cout << "Invalid key. Use exactly 16 hexadecimal digits (0-9, A-F or a-f), without spaces or a 0x prefix.\n";
    }

    des::Key key{};
    std::cout << "\n1. Convert each pair of hexadecimal digits to an 8-bit byte:\n"
              << "Byte  Hex  Binary\n";
    for (std::size_t i{}; i < key.size(); ++i)
    {
        key[i] = static_cast<unsigned char>(
            hexValue(input[2 * i]) * 16 + hexValue(input[2 * i + 1]));
        std::cout << std::setw(4) << i + 1 << "  "
                  << input.substr(2 * i, 2) << "   "
                  << std::bitset<8>{key[i]} << '\n';
    }

    const auto bits{des::keyBits(key)};
    std::cout << "\nK (64 bits): ";
    printGrouped(bits.to_string(), 8);

    std::cout << "\n2. PC-1 table (input bit positions, numbered from the left):\n";
    for (std::size_t i{}; i < des::pc1.size(); ++i)
        std::cout << std::setw(3) << des::pc1[i]
                  << ((i + 1) % 7 == 0 ? '\n' : ' ');

    std::cout << "\nDiscarded parity positions: 8, 16, 24, 32, 40, 48, 56, 64.\n"
              << "The supplied key bits are used unchanged before PC-1.\n"
              << "\n3. Apply PC-1, reading the table row by row:\n"
              << "Output bit  Input bit  Value\n";
    const auto result{des::permuteKey(bits)};
    for (std::size_t i{}; i < des::pc1.size(); ++i)
        std::cout << std::setw(10) << i + 1 << "  "
                  << std::setw(9) << des::pc1[i] << "  "
                  << result[55 - i] << '\n';

    std::cout << "\nK+ (56 bits): " << result << '\n'
              << "K+ grouped by PC-1 rows: ";
    printGrouped(result.to_string(), 7);

    return 0;
}
