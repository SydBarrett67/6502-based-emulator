#include <iostream>
#include "../headers/helpers.h"
#include "../headers/Memory.h"
#include "../headers/CPU.h"

int main(int argc, char *argv[]) {
	
	setRawMode();

	Memory mem;

	CPU cpu(mem);

	std::vector<uint8_t> bytes = loadFromFile(argv[1]);
	
	mem.load(0xFF00, bytes);
	
	cpu.executeProgram(0xFF00);

	mem.printMem();	

	std::cout << std::endl;

	restoreMode();

	return 0;
}
