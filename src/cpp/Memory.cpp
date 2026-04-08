#include "../headers/Memory.h"
#include <iostream>
#include <iomanip>
#include <sys/select.h>
#include <unistd.h>


int Memory::getSize() { return MEM_SIZE; }

bool Memory::inputAvailable() {
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    struct timeval tv = {0, 0};
    return select(1, &fds, NULL, NULL, &tv) > 0;
}

uint8_t Memory::get(int addr) {
    switch (addr) {
        case 0xD011:
            return inputAvailable() ? 0x80 : 0x00;
        case 0xD010: {
            char c = std::cin.get();
	    if (c == '\n') c = '\r';
            return (uint8_t)c | 0x80;
        }
        case 0xD012:
            return 0x00;
        default:
            if (addr < MEM_SIZE && addr >= 0) return MEM[addr];
            else return 0x00;
    }
}

void Memory::set(int addr, uint8_t data) {

	if (addr == 0xD012) {
		char c = data & 0x7F;
		if (c == '\r') std::cout << "\r\n";
		else std::cout << (char)c;
		std::cout.flush();
		return;
	}

	if (addr < MEM_SIZE && addr > 0) MEM[addr] = data;
}

void Memory::load(int startAddr, std::vector<uint8_t> data) {
	for (int i = 0; i < data.size(); i++) {
		MEM[startAddr + i] = data[i];
	}
}

// (prints whole mem space data)
void Memory::printMem() {
    bool skipping = false;
    for (int i = 0; i < MEM_SIZE; i += 16) {
        // controlla se la riga è tutta zero
        bool allZero = true;
        for (int j = 0; j < 16 && i+j < MEM_SIZE; j++)
            if (MEM[i+j] != 0) { allZero = false; break; }

        if (allZero) {
            if (!skipping) {
                std::cout << "          . . .\n";
                skipping = true;
            }
            continue;
        }

        skipping = false;
        std::cout << std::hex << std::setw(4) << std::setfill('0') << i << ": ";
        for (int j = 0; j < 16 && i+j < MEM_SIZE; j++)
            std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)MEM[i+j] << " ";
        std::cout << "\n";
    }
}
