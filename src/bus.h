#pragma once

#include <stdint.h>

class Bus {
public:

    __attribute__((always_inline))
    inline uint8_t cpuRead(uint16_t address) const {

        if (address < 0x2000)
            return _ram[address & 0x07FF];

        return _testMemory[address - 0x2000];
    }

    __attribute__((always_inline))
    inline void cpuWrite(
        uint16_t address,
        uint8_t value)
    {
        if (address < 0x2000)
            _ram[address & 0x07FF] = value;
        else
            _testMemory[address - 0x2000] = value;
    }

    void load(
        uint16_t address,
        const uint8_t* data,
        uint16_t size
    );

private:

    uint8_t _ram[2048] = {};

    uint8_t _testMemory[65536 - 0x2000] = {};
};