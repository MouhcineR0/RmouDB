#include "../../include/DatabaseAPI.hpp"

uint32_t readUint32(const char *bytes)
{
    uint32_t n = 0;
    for (int i = 0; i < 4; i++)
        n |= static_cast<uint32_t>(static_cast<unsigned char>(bytes[i])) << (8 * i);
    return n;
}

void appendUint32(string &buffer, uint32_t n)
{
    for (int i = 0; i < 4; i++)
        buffer.push_back(static_cast<char>((n >> (8 * i)) & 0xFF));
}