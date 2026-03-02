#pragma once

#include <stdint.h>

uint32_t convert_to_little_endian(const unsigned char* bytes)
{
    return (uint32_t)
    (
        (bytes[0] << 24) |
        (bytes[1] << 16) |
        (bytes[2] << 8)  |
        (bytes[3])
    );
}