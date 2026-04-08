#include <iostream>
#include <iomanip>
#include "../headers/CPU.h"
#include "../headers/Memory.h"

void CPU::executeProgram(int startAddr) {

	progCounter = startAddr;

	bool terminated = false;
	do {
		if ((flagRegister >> 4) & 1) terminated = true;

		uint8_t opcode = mem.get(progCounter);
		
		if (progCounter >= mem.getSize()) { 
			std::cout << "PC out of bounds\n"; 
			break; 
		}

//		std::cout << "PC: 0x" << std::hex << std::setw(2) << std::setfill('0') << progCounter << " OP: 0x" << (int)mem.get(progCounter) << std::endl;

		if (opcodes.count(opcode)) {
			opcodes[opcode]();
		}
		else {
			std::cout << "OpCode " << opcode << " not recognised." << std::endl; 
			terminated=true;
		}

//		std::cout << "OpCode executed: " << std::hex << (int)opcode << std::endl;	

	} while (!terminated);


	CPU::printStatus();
}

void CPU::setFlag(int bit, bool val) {
    if (val) flagRegister |= (1 << bit);
    else flagRegister &= ~(1 << bit);
}
bool CPU::getFlag(int bit) {
    return (flagRegister >> bit) & 1;
}
void CPU::updateNZ(uint8_t val) {
    setFlag(1, val == 0);
    setFlag(7, (val & 0x80) != 0);
}

void CPU::printStatus() {
	std::cout << "-----------------------------------------------" << std::endl;
	std::cout << "Program execution finished. Printing status... " << "\n\n";
	std::cout << "RegA: " << std::hex << std::setw(2) << std::setfill('0') << (int)regA << std::endl;
	std::cout << "RegX: " << std::hex << std::setw(2) << std::setfill('0') << (int)regX << std::endl;
	std::cout << "RegY: " << std::hex << std::setw(2) << std::setfill('0') << (int)regY << std::endl;
	std::cout << "Program Counter: " << std::hex << std::setw(2) << std::setfill('0') << (int)progCounter << std::endl;
}


CPU::CPU (Memory& memRef) : mem(memRef) {

	// LDA
	opcodes[0xA9] = [&]() { regA = mem.get(progCounter + 1); updateNZ(regA); progCounter += 2; };
	opcodes[0xA5] = [&]() { regA = mem.get(mem.get(progCounter + 1)); updateNZ(regA); progCounter += 2; };
	opcodes[0xB5] = [&]() { regA = mem.get(mem.get(progCounter + 1) + regX); updateNZ(regA); progCounter += 2; };
	opcodes[0xAD] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); regA = mem.get(addr); updateNZ(regA); progCounter += 3; };
	opcodes[0xBD] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regX; regA = mem.get(addr); updateNZ(regA); progCounter += 3; };
	opcodes[0xB9] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regY; regA = mem.get(addr); updateNZ(regA); progCounter += 3; };
	opcodes[0xA1] = [&]() { uint8_t zp = mem.get(progCounter+1) + regX; uint16_t addr = mem.get(zp) | (mem.get(zp+1)<<8); regA = mem.get(addr); updateNZ(regA); progCounter += 2; };
	opcodes[0xB1] = [&]() { uint8_t zp = mem.get(progCounter+1); uint16_t addr = (mem.get(zp) | (mem.get(zp+1)<<8)) + regY; regA = mem.get(addr); updateNZ(regA); progCounter += 2; };

	// LDX
	opcodes[0xA2] = [&]() { regX = mem.get(progCounter + 1); updateNZ(regX); progCounter += 2; };
	opcodes[0xA6] = [&]() { regX = mem.get(mem.get(progCounter + 1)); updateNZ(regX); progCounter += 2; };
	opcodes[0xB6] = [&]() { regX = mem.get(mem.get(progCounter + 1) + regY); updateNZ(regX); progCounter += 2; };
	opcodes[0xAE] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); regX = mem.get(addr); updateNZ(regX); progCounter += 3; };
	opcodes[0xBE] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regY; regX = mem.get(addr); updateNZ(regX); progCounter += 3; };

	// LDY
	opcodes[0xA0] = [&]() { regY = mem.get(progCounter + 1); updateNZ(regY); progCounter += 2; };
	opcodes[0xA4] = [&]() { regY = mem.get(mem.get(progCounter + 1)); updateNZ(regY); progCounter += 2; };
	opcodes[0xB4] = [&]() { regY = mem.get(mem.get(progCounter + 1) + regX); updateNZ(regY); progCounter += 2; };
	opcodes[0xAC] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); regY = mem.get(addr); updateNZ(regY); progCounter += 3; };
	opcodes[0xBC] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regX; regY = mem.get(addr); updateNZ(regY); progCounter += 3; };

	// STA
	opcodes[0x85] = [&]() { mem.set(mem.get(progCounter + 1), regA); progCounter += 2; };
	opcodes[0x95] = [&]() { mem.set(mem.get(progCounter + 1) + regX, regA); progCounter += 2; };
	opcodes[0x8D] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); mem.set(addr, regA); progCounter += 3; };
	opcodes[0x9D] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regX; mem.set(addr, regA); progCounter += 3; };
	opcodes[0x99] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regY; mem.set(addr, regA); progCounter += 3; };
	opcodes[0x81] = [&]() { uint8_t zp = mem.get(progCounter+1) + regX; uint16_t addr = mem.get(zp) | (mem.get(zp+1)<<8); mem.set(addr, regA); progCounter += 2; };
	opcodes[0x91] = [&]() { uint8_t zp = mem.get(progCounter+1); uint16_t addr = (mem.get(zp) | (mem.get(zp+1)<<8)) + regY; mem.set(addr, regA); progCounter += 2; };

	// STX
	opcodes[0x86] = [&]() { mem.set(mem.get(progCounter + 1), regX); progCounter += 2; };
	opcodes[0x96] = [&]() { mem.set(mem.get(progCounter + 1) + regY, regX); progCounter += 2; };
	opcodes[0x8E] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); mem.set(addr, regX); progCounter += 3; };

	// STY
	opcodes[0x84] = [&]() { mem.set(mem.get(progCounter + 1), regY); progCounter += 2; };
	opcodes[0x94] = [&]() { mem.set(mem.get(progCounter + 1) + regX, regY); progCounter += 2; };
	opcodes[0x8C] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); mem.set(addr, regY); progCounter += 3; };

	// Trasferimento registri
	opcodes[0xAA] = [&]() { regX = regA; updateNZ(regX); progCounter++; };
	opcodes[0xA8] = [&]() { regY = regA; updateNZ(regY); progCounter++; };
	opcodes[0x8A] = [&]() { regA = regX; updateNZ(regA); progCounter++; };
	opcodes[0x98] = [&]() { regA = regY; updateNZ(regA); progCounter++; };
	opcodes[0xBA] = [&]() { regX = stckPtr; updateNZ(regX); progCounter++; };
	opcodes[0x9A] = [&]() { stckPtr = regX; progCounter++; };

	// Stack
	opcodes[0x48] = [&]() { mem.set(0x0100 + stckPtr, regA); stckPtr--; progCounter++; };
	opcodes[0x08] = [&]() { mem.set(0x0100 + stckPtr, flagRegister); stckPtr--; progCounter++; };
	opcodes[0x68] = [&]() { stckPtr++; regA = mem.get(0x0100 + stckPtr); updateNZ(regA); progCounter++; };
	opcodes[0x28] = [&]() { stckPtr++; flagRegister = mem.get(0x0100 + stckPtr); progCounter++; };

	// ADC
	opcodes[0x69] = [&]() { uint16_t res = regA + mem.get(progCounter+1) + getFlag(0); setFlag(0, res > 0xFF); setFlag(6, (~(regA ^ mem.get(progCounter+1)) & (regA ^ res) & 0x80)); regA = res & 0xFF; updateNZ(regA); progCounter += 2; };
	opcodes[0x65] = [&]() { uint8_t val = mem.get(mem.get(progCounter+1)); uint16_t res = regA + val + getFlag(0); setFlag(0, res > 0xFF); setFlag(6, (~(regA ^ val) & (regA ^ res) & 0x80)); regA = res & 0xFF; updateNZ(regA); progCounter += 2; };
	opcodes[0x75] = [&]() { uint8_t val = mem.get(mem.get(progCounter+1) + regX); uint16_t res = regA + val + getFlag(0); setFlag(0, res > 0xFF); setFlag(6, (~(regA ^ val) & (regA ^ res) & 0x80)); regA = res & 0xFF; updateNZ(regA); progCounter += 2; };
	opcodes[0x6D] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); uint8_t val = mem.get(addr); uint16_t res = regA + val + getFlag(0); setFlag(0, res > 0xFF); setFlag(6, (~(regA ^ val) & (regA ^ res) & 0x80)); regA = res & 0xFF; updateNZ(regA); progCounter += 3; };
	opcodes[0x7D] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regX; uint8_t val = mem.get(addr); uint16_t res = regA + val + getFlag(0); setFlag(0, res > 0xFF); setFlag(6, (~(regA ^ val) & (regA ^ res) & 0x80)); regA = res & 0xFF; updateNZ(regA); progCounter += 3; };
	opcodes[0x79] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regY; uint8_t val = mem.get(addr); uint16_t res = regA + val + getFlag(0); setFlag(0, res > 0xFF); setFlag(6, (~(regA ^ val) & (regA ^ res) & 0x80)); regA = res & 0xFF; updateNZ(regA); progCounter += 3; };
	opcodes[0x61] = [&]() { uint8_t zp = mem.get(progCounter+1) + regX; uint16_t addr = mem.get(zp) | (mem.get(zp+1)<<8); uint8_t val = mem.get(addr); uint16_t res = regA + val + getFlag(0); setFlag(0, res > 0xFF); setFlag(6, (~(regA ^ val) & (regA ^ res) & 0x80)); regA = res & 0xFF; updateNZ(regA); progCounter += 2; };
	opcodes[0x71] = [&]() { uint8_t zp = mem.get(progCounter+1); uint16_t addr = (mem.get(zp) | (mem.get(zp+1)<<8)) + regY; uint8_t val = mem.get(addr); uint16_t res = regA + val + getFlag(0); setFlag(0, res > 0xFF); setFlag(6, (~(regA ^ val) & (regA ^ res) & 0x80)); regA = res & 0xFF; updateNZ(regA); progCounter += 2; };

	// SBC
	opcodes[0xE9] = [&]() { uint8_t val = mem.get(progCounter+1) ^ 0xFF; uint16_t res = regA + val + getFlag(0); setFlag(0, res > 0xFF); setFlag(6, (~(regA ^ val) & (regA ^ res) & 0x80)); regA = res & 0xFF; updateNZ(regA); progCounter += 2; };
	opcodes[0xE5] = [&]() { uint8_t val = mem.get(mem.get(progCounter+1)) ^ 0xFF; uint16_t res = regA + val + getFlag(0); setFlag(0, res > 0xFF); setFlag(6, (~(regA ^ val) & (regA ^ res) & 0x80)); regA = res & 0xFF; updateNZ(regA); progCounter += 2; };
	opcodes[0xF5] = [&]() { uint8_t val = mem.get(mem.get(progCounter+1) + regX) ^ 0xFF; uint16_t res = regA + val + getFlag(0); setFlag(0, res > 0xFF); setFlag(6, (~(regA ^ val) & (regA ^ res) & 0x80)); regA = res & 0xFF; updateNZ(regA); progCounter += 2; };
	opcodes[0xED] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); uint8_t val = mem.get(addr) ^ 0xFF; uint16_t res = regA + val + getFlag(0); setFlag(0, res > 0xFF); setFlag(6, (~(regA ^ val) & (regA ^ res) & 0x80)); regA = res & 0xFF; updateNZ(regA); progCounter += 3; };
	opcodes[0xFD] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regX; uint8_t val = mem.get(addr) ^ 0xFF; uint16_t res = regA + val + getFlag(0); setFlag(0, res > 0xFF); setFlag(6, (~(regA ^ val) & (regA ^ res) & 0x80)); regA = res & 0xFF; updateNZ(regA); progCounter += 3; };
	opcodes[0xF9] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regY; uint8_t val = mem.get(addr) ^ 0xFF; uint16_t res = regA + val + getFlag(0); setFlag(0, res > 0xFF); setFlag(6, (~(regA ^ val) & (regA ^ res) & 0x80)); regA = res & 0xFF; updateNZ(regA); progCounter += 3; };
	opcodes[0xE1] = [&]() { uint8_t zp = mem.get(progCounter+1) + regX; uint16_t addr = mem.get(zp) | (mem.get(zp+1)<<8); uint8_t val = mem.get(addr) ^ 0xFF; uint16_t res = regA + val + getFlag(0); setFlag(0, res > 0xFF); setFlag(6, (~(regA ^ val) & (regA ^ res) & 0x80)); regA = res & 0xFF; updateNZ(regA); progCounter += 2; };
	opcodes[0xF1] = [&]() { uint8_t zp = mem.get(progCounter+1); uint16_t addr = (mem.get(zp) | (mem.get(zp+1)<<8)) + regY; uint8_t val = mem.get(addr) ^ 0xFF; uint16_t res = regA + val + getFlag(0); setFlag(0, res > 0xFF); setFlag(6, (~(regA ^ val) & (regA ^ res) & 0x80)); regA = res & 0xFF; updateNZ(regA); progCounter += 2; };

	// INC
	opcodes[0xE6] = [&]() { uint8_t addr = mem.get(progCounter+1); mem.set(addr, mem.get(addr)+1); updateNZ(mem.get(addr)); progCounter += 2; };
	opcodes[0xF6] = [&]() { uint8_t addr = mem.get(progCounter+1) + regX; mem.set(addr, mem.get(addr)+1); updateNZ(mem.get(addr)); progCounter += 2; };
	opcodes[0xEE] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); mem.set(addr, mem.get(addr)+1); updateNZ(mem.get(addr)); progCounter += 3; };
	opcodes[0xFE] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regX; mem.set(addr, mem.get(addr)+1); updateNZ(mem.get(addr)); progCounter += 3; };

	// DEC
	opcodes[0xC6] = [&]() { uint8_t addr = mem.get(progCounter+1); mem.set(addr, mem.get(addr)-1); updateNZ(mem.get(addr)); progCounter += 2; };
	opcodes[0xD6] = [&]() { uint8_t addr = mem.get(progCounter+1) + regX; mem.set(addr, mem.get(addr)-1); updateNZ(mem.get(addr)); progCounter += 2; };
	opcodes[0xCE] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); mem.set(addr, mem.get(addr)-1); updateNZ(mem.get(addr)); progCounter += 3; };
	opcodes[0xDE] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regX; mem.set(addr, mem.get(addr)-1); updateNZ(mem.get(addr)); progCounter += 3; };

	// INX INY DEX DEY
	opcodes[0xE8] = [&]() { regX++; updateNZ(regX); progCounter++; };
	opcodes[0xC8] = [&]() { regY++; updateNZ(regY); progCounter++; };
	opcodes[0xCA] = [&]() { regX--; updateNZ(regX); progCounter++; };
	opcodes[0x88] = [&]() { regY--; updateNZ(regY); progCounter++; };

	// AND
	opcodes[0x29] = [&]() { regA &= mem.get(progCounter+1); updateNZ(regA); progCounter += 2; };
	opcodes[0x25] = [&]() { regA &= mem.get(mem.get(progCounter+1)); updateNZ(regA); progCounter += 2; };
	opcodes[0x35] = [&]() { regA &= mem.get(mem.get(progCounter+1) + regX); updateNZ(regA); progCounter += 2; };
	opcodes[0x2D] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); regA &= mem.get(addr); updateNZ(regA); progCounter += 3; };
	opcodes[0x3D] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regX; regA &= mem.get(addr); updateNZ(regA); progCounter += 3; };
	opcodes[0x39] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regY; regA &= mem.get(addr); updateNZ(regA); progCounter += 3; };
	opcodes[0x21] = [&]() { uint8_t zp = mem.get(progCounter+1) + regX; uint16_t addr = mem.get(zp) | (mem.get(zp+1)<<8); regA &= mem.get(addr); updateNZ(regA); progCounter += 2; };
	opcodes[0x31] = [&]() { uint8_t zp = mem.get(progCounter+1); uint16_t addr = (mem.get(zp) | (mem.get(zp+1)<<8)) + regY; regA &= mem.get(addr); updateNZ(regA); progCounter += 2; };

	// ORA
	opcodes[0x09] = [&]() { regA |= mem.get(progCounter+1); updateNZ(regA); progCounter += 2; };
	opcodes[0x05] = [&]() { regA |= mem.get(mem.get(progCounter+1)); updateNZ(regA); progCounter += 2; };
	opcodes[0x15] = [&]() { regA |= mem.get(mem.get(progCounter+1) + regX); updateNZ(regA); progCounter += 2; };
	opcodes[0x0D] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); regA |= mem.get(addr); updateNZ(regA); progCounter += 3; };
	opcodes[0x1D] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regX; regA |= mem.get(addr); updateNZ(regA); progCounter += 3; };
	opcodes[0x19] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regY; regA |= mem.get(addr); updateNZ(regA); progCounter += 3; };
	opcodes[0x01] = [&]() { uint8_t zp = mem.get(progCounter+1) + regX; uint16_t addr = mem.get(zp) | (mem.get(zp+1)<<8); regA |= mem.get(addr); updateNZ(regA); progCounter += 2; };
	opcodes[0x11] = [&]() { uint8_t zp = mem.get(progCounter+1); uint16_t addr = (mem.get(zp) | (mem.get(zp+1)<<8)) + regY; regA |= mem.get(addr); updateNZ(regA); progCounter += 2; };

	// EOR
	opcodes[0x49] = [&]() { regA ^= mem.get(progCounter+1); updateNZ(regA); progCounter += 2; };
	opcodes[0x45] = [&]() { regA ^= mem.get(mem.get(progCounter+1)); updateNZ(regA); progCounter += 2; };
	opcodes[0x55] = [&]() { regA ^= mem.get(mem.get(progCounter+1) + regX); updateNZ(regA); progCounter += 2; };
	opcodes[0x4D] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); regA ^= mem.get(addr); updateNZ(regA); progCounter += 3; };
	opcodes[0x5D] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regX; regA ^= mem.get(addr); updateNZ(regA); progCounter += 3; };
	opcodes[0x59] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regY; regA ^= mem.get(addr); updateNZ(regA); progCounter += 3; };
	opcodes[0x41] = [&]() { uint8_t zp = mem.get(progCounter+1) + regX; uint16_t addr = mem.get(zp) | (mem.get(zp+1)<<8); regA ^= mem.get(addr); updateNZ(regA); progCounter += 2; };
	opcodes[0x51] = [&]() { uint8_t zp = mem.get(progCounter+1); uint16_t addr = (mem.get(zp) | (mem.get(zp+1)<<8)) + regY; regA ^= mem.get(addr); updateNZ(regA); progCounter += 2; };

	// ASL
	opcodes[0x0A] = [&]() { setFlag(0, regA & 0x80); regA <<= 1; updateNZ(regA); progCounter++; };
	opcodes[0x06] = [&]() { uint8_t addr = mem.get(progCounter+1); uint8_t val = mem.get(addr); setFlag(0, val & 0x80); val <<= 1; mem.set(addr, val); updateNZ(val); progCounter += 2; };
	opcodes[0x16] = [&]() { uint8_t addr = mem.get(progCounter+1) + regX; uint8_t val = mem.get(addr); setFlag(0, val & 0x80); val <<= 1; mem.set(addr, val); updateNZ(val); progCounter += 2; };
	opcodes[0x0E] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); uint8_t val = mem.get(addr); setFlag(0, val & 0x80); val <<= 1; mem.set(addr, val); updateNZ(val); progCounter += 3; };
	opcodes[0x1E] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regX; uint8_t val = mem.get(addr); setFlag(0, val & 0x80); val <<= 1; mem.set(addr, val); updateNZ(val); progCounter += 3; };

	// LSR
	opcodes[0x4A] = [&]() { setFlag(0, regA & 0x01); regA >>= 1; updateNZ(regA); progCounter++; };
	opcodes[0x46] = [&]() { uint8_t addr = mem.get(progCounter+1); uint8_t val = mem.get(addr); setFlag(0, val & 0x01); val >>= 1; mem.set(addr, val); updateNZ(val); progCounter += 2; };
	opcodes[0x56] = [&]() { uint8_t addr = mem.get(progCounter+1) + regX; uint8_t val = mem.get(addr); setFlag(0, val & 0x01); val >>= 1; mem.set(addr, val); updateNZ(val); progCounter += 2; };
	opcodes[0x4E] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); uint8_t val = mem.get(addr); setFlag(0, val & 0x01); val >>= 1; mem.set(addr, val); updateNZ(val); progCounter += 3; };
	opcodes[0x5E] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regX; uint8_t val = mem.get(addr); setFlag(0, val & 0x01); val >>= 1; mem.set(addr, val); updateNZ(val); progCounter += 3; };

	// ROL
	opcodes[0x2A] = [&]() { bool oldC = getFlag(0); setFlag(0, regA & 0x80); regA = (regA << 1) | oldC; updateNZ(regA); progCounter++; };
	opcodes[0x26] = [&]() { uint8_t addr = mem.get(progCounter+1); uint8_t val = mem.get(addr); bool oldC = getFlag(0); setFlag(0, val & 0x80); val = (val << 1) | oldC; mem.set(addr, val); updateNZ(val); progCounter += 2; };
	opcodes[0x36] = [&]() { uint8_t addr = mem.get(progCounter+1) + regX; uint8_t val = mem.get(addr); bool oldC = getFlag(0); setFlag(0, val & 0x80); val = (val << 1) | oldC; mem.set(addr, val); updateNZ(val); progCounter += 2; };
	opcodes[0x2E] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); uint8_t val = mem.get(addr); bool oldC = getFlag(0); setFlag(0, val & 0x80); val = (val << 1) | oldC; mem.set(addr, val); updateNZ(val); progCounter += 3; };
	opcodes[0x3E] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regX; uint8_t val = mem.get(addr); bool oldC = getFlag(0); setFlag(0, val & 0x80); val = (val << 1) | oldC; mem.set(addr, val); updateNZ(val); progCounter += 3; };

	// ROR
	opcodes[0x6A] = [&]() { bool oldC = getFlag(0); setFlag(0, regA & 0x01); regA = (regA >> 1) | (oldC << 7); updateNZ(regA); progCounter++; };
	opcodes[0x66] = [&]() { uint8_t addr = mem.get(progCounter+1); uint8_t val = mem.get(addr); bool oldC = getFlag(0); setFlag(0, val & 0x01); val = (val >> 1) | (oldC << 7); mem.set(addr, val); updateNZ(val); progCounter += 2; };
	opcodes[0x76] = [&]() { uint8_t addr = mem.get(progCounter+1) + regX; uint8_t val = mem.get(addr); bool oldC = getFlag(0); setFlag(0, val & 0x01); val = (val >> 1) | (oldC << 7); mem.set(addr, val); updateNZ(val); progCounter += 2; };
	opcodes[0x6E] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); uint8_t val = mem.get(addr); bool oldC = getFlag(0); setFlag(0, val & 0x01); val = (val >> 1) | (oldC << 7); mem.set(addr, val); updateNZ(val); progCounter += 3; };
	opcodes[0x7E] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regX; uint8_t val = mem.get(addr); bool oldC = getFlag(0); setFlag(0, val & 0x01); val = (val >> 1) | (oldC << 7); mem.set(addr, val); updateNZ(val); progCounter += 3; };

	// CMP
	opcodes[0xC9] = [&]() { uint8_t val = mem.get(progCounter+1); setFlag(0, regA >= val); setFlag(1, regA == val); setFlag(7, (regA - val) & 0x80); progCounter += 2; };
	opcodes[0xC5] = [&]() { uint8_t val = mem.get(mem.get(progCounter+1)); setFlag(0, regA >= val); setFlag(1, regA == val); setFlag(7, (regA - val) & 0x80); progCounter += 2; };
	opcodes[0xD5] = [&]() { uint8_t val = mem.get(mem.get(progCounter+1) + regX); setFlag(0, regA >= val); setFlag(1, regA == val); setFlag(7, (regA - val) & 0x80); progCounter += 2; };
	opcodes[0xCD] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); uint8_t val = mem.get(addr); setFlag(0, regA >= val); setFlag(1, regA == val); setFlag(7, (regA - val) & 0x80); progCounter += 3; };
	opcodes[0xDD] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regX; uint8_t val = mem.get(addr); setFlag(0, regA >= val); setFlag(1, regA == val); setFlag(7, (regA - val) & 0x80); progCounter += 3; };
	opcodes[0xD9] = [&]() { uint16_t addr = (mem.get(progCounter+1) | (mem.get(progCounter+2)<<8)) + regY; uint8_t val = mem.get(addr); setFlag(0, regA >= val); setFlag(1, regA == val); setFlag(7, (regA - val) & 0x80); progCounter += 3; };
	opcodes[0xC1] = [&]() { uint8_t zp = mem.get(progCounter+1) + regX; uint16_t addr = mem.get(zp) | (mem.get(zp+1)<<8); uint8_t val = mem.get(addr); setFlag(0, regA >= val); setFlag(1, regA == val); setFlag(7, (regA - val) & 0x80); progCounter += 2; };
	opcodes[0xD1] = [&]() { uint8_t zp = mem.get(progCounter+1); uint16_t addr = (mem.get(zp) | (mem.get(zp+1)<<8)) + regY; uint8_t val = mem.get(addr); setFlag(0, regA >= val); setFlag(1, regA == val); setFlag(7, (regA - val) & 0x80); progCounter += 2; };

	// CPX
	opcodes[0xE0] = [&]() { uint8_t val = mem.get(progCounter+1); setFlag(0, regX >= val); setFlag(1, regX == val); setFlag(7, (regX - val) & 0x80); progCounter += 2; };
	opcodes[0xE4] = [&]() { uint8_t val = mem.get(mem.get(progCounter+1)); setFlag(0, regX >= val); setFlag(1, regX == val); setFlag(7, (regX - val) & 0x80); progCounter += 2; };
	opcodes[0xEC] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); uint8_t val = mem.get(addr); setFlag(0, regX >= val); setFlag(1, regX == val); setFlag(7, (regX - val) & 0x80); progCounter += 3; };

	// CPY
	opcodes[0xC0] = [&]() { uint8_t val = mem.get(progCounter+1); setFlag(0, regY >= val); setFlag(1, regY == val); setFlag(7, (regY - val) & 0x80); progCounter += 2; };
	opcodes[0xC4] = [&]() { uint8_t val = mem.get(mem.get(progCounter+1)); setFlag(0, regY >= val); setFlag(1, regY == val); setFlag(7, (regY - val) & 0x80); progCounter += 2; };
	opcodes[0xCC] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); uint8_t val = mem.get(addr); setFlag(0, regY >= val); setFlag(1, regY == val); setFlag(7, (regY - val) & 0x80); progCounter += 3; };

	// BIT
	opcodes[0x24] = [&]() { uint8_t val = mem.get(mem.get(progCounter+1)); setFlag(1, (regA & val) == 0); setFlag(6, val & 0x40); setFlag(7, val & 0x80); progCounter += 2; };
	opcodes[0x2C] = [&]() { uint16_t addr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); uint8_t val = mem.get(addr); setFlag(1, (regA & val) == 0); setFlag(6, val & 0x40); setFlag(7, val & 0x80); progCounter += 3; };

	// Branch
	opcodes[0x90] = [&]() { int8_t off = mem.get(progCounter+1); progCounter += 2; if (!getFlag(0)) progCounter += off; };
	opcodes[0xB0] = [&]() { int8_t off = mem.get(progCounter+1); progCounter += 2; if ( getFlag(0)) progCounter += off; };
	opcodes[0xF0] = [&]() { int8_t off = mem.get(progCounter+1); progCounter += 2; if ( getFlag(1)) progCounter += off; };
	opcodes[0x30] = [&]() { int8_t off = mem.get(progCounter+1); progCounter += 2; if ( getFlag(7)) progCounter += off; };
	opcodes[0xD0] = [&]() { int8_t off = mem.get(progCounter+1); progCounter += 2; if (!getFlag(1)) progCounter += off; };
	opcodes[0x10] = [&]() { int8_t off = mem.get(progCounter+1); progCounter += 2; if (!getFlag(7)) progCounter += off; };
	opcodes[0x50] = [&]() { int8_t off = mem.get(progCounter+1); progCounter += 2; if (!getFlag(6)) progCounter += off; };
	opcodes[0x70] = [&]() { int8_t off = mem.get(progCounter+1); progCounter += 2; if ( getFlag(6)) progCounter += off; };

	// JMP
	opcodes[0x4C] = [&]() { progCounter = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); };
	opcodes[0x6C] = [&]() { uint16_t ptr = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); progCounter = mem.get(ptr) | (mem.get(ptr+1)<<8); };

	// JSR
	opcodes[0x20] = [&]() { uint16_t ret = progCounter + 2; mem.set(0x0100 + stckPtr, ret >> 8); stckPtr--; mem.set(0x0100 + stckPtr, ret & 0xFF); stckPtr--; progCounter = mem.get(progCounter+1) | (mem.get(progCounter+2)<<8); };

	// RTS
	opcodes[0x60] = [&]() { stckPtr++; uint16_t lo = mem.get(0x0100 + stckPtr); stckPtr++; uint16_t hi = mem.get(0x0100 + stckPtr); progCounter = (hi << 8 | lo) + 1; };

	// RTI
	opcodes[0x40] = [&]() { stckPtr++; flagRegister = mem.get(0x0100 + stckPtr); stckPtr++; uint16_t lo = mem.get(0x0100 + stckPtr); stckPtr++; uint16_t hi = mem.get(0x0100 + stckPtr); progCounter = hi << 8 | lo; };

	// Flag
	opcodes[0x18] = [&]() { setFlag(0, false); progCounter++; };
	opcodes[0xD8] = [&]() { setFlag(3, false); progCounter++; };
	opcodes[0x58] = [&]() { setFlag(2, false); progCounter++; };
	opcodes[0xB8] = [&]() { setFlag(6, false); progCounter++; };
	opcodes[0x38] = [&]() { setFlag(0, true);  progCounter++; };
	opcodes[0xF8] = [&]() { setFlag(3, true);  progCounter++; };
	opcodes[0x78] = [&]() { setFlag(2, true);  progCounter++; };

	// NOP
	opcodes[0xEA] = [&]() { progCounter++; };

	// BRK
	opcodes[0x00] = [&]() { setFlag(4, true); /* gestisci interrupt */ progCounter++; };
}
