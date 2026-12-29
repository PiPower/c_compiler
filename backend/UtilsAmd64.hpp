#pragma once

#include <cstdint>
#include <stdexcept>

#include "AssmAmd64.hpp"

namespace Amd64
{

constexpr OpSize toOpsSize(uint32_t size)
{
    switch (size)
    {
    case 1: return BYTE;
    case 2: return WORD;
    case 4: return DWORD;
    case 8: return QWORD;
    default: throw std::invalid_argument("Unsupported AMD64 operand size");
    }
}

}
