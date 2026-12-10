#include "bus.h"

void Bus::load(
    uint16_t address,
    const uint8_t* data,
    uint16_t size)
{
    for (uint32_t i = 0;
         i < size && uint32_t(address) + i < 65536;
         i++)
    {
        cpuWrite(uint16_t(address + i), data[i]);
    }
}