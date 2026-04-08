#pragma once

#include <iostream>
#include <unordered_map>
#include <functional>
#include <cstdint>
#include "Memory.h"

class CPU {
        public:
                void executeProgram(int startAddr);
		void printStatus();

		CPU (Memory& memRef); 

        private:
		// Flag register helpers
		void setFlag(int bit, bool val);
		bool getFlag(int bit);
		void updateNZ(uint8_t val);

                // Memory reference
                Memory& mem;

                // Program Counter
                int progCounter = 0x0000;

                // Stack pointer
                int stckPtr = 0x00;

                // Flags register
                int flagRegister = 0b0000000;

                // Internal registers
                uint8_t regA;
                uint8_t regX;
                uint8_t regY;


                // OPCODES
                std::unordered_map<int, std::function<void()>> opcodes;
};

