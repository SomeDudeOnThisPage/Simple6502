#include <iostream>

#include "simple_system_simulator.hpp"
#include "bus.hpp"
#include "memory.hpp"

#include "mos6502/mos6502.hpp"

int main(/* int argc, char* argv[] */)
{
    std::cout << "Hello World!" << std::endl;

    simpsys::Bus<uint16_t, uint8_t> bus;
    bus.Attach({0x0000, 0x7FFF}, std::make_unique<simpsys::Ram<uint16_t>>(0x7FFF));

    // ADD rs1 rs2 rs3
                    //  op0   rs1  rt2  rd3  00000ADD
    bus.Write(0x0000, 0b00000000001000100001100000100000);
    bus.Write(0x0004, 0b00100000001000101000000000000000);

    simpsys::mos6502::CMos6502 cpu(bus);
    return EXIT_SUCCESS;
}
