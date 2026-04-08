#pragma once

#include <cstdint>
#include <vector>

class Memory {
	public:
		
		int getSize();
		uint8_t get(int addr);
		void set(int addr, uint8_t data);
		void load(int startAddr, std::vector<uint8_t> data);
		void printMem();

	private:
		bool inputAvailable();

		const int MEM_SIZE = 0x10000;
		std::vector<uint8_t> MEM = std::vector<uint8_t>(MEM_SIZE, 0x00);
};
