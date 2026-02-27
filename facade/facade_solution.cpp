/*
 * DESIGN QUESTION (Facade Pattern):
 *
 * You are given a program that simulates a computer startup process.
 * Currently, the client code must interact directly with all the subsystems:
 * - CPU
 * - Memory
 * - HardDrive
 *
 * This tightly couples the client code to the implementation details of the subsystems.
 *
 * ❓ Your task:
 * Refactor this program using the **Facade Design Pattern**.
 * Implement a `Computer` class that provides a simplified interface (e.g., `startComputer()`),
 * hiding the internal complexity of the CPU, Memory, and HardDrive subsystems.
 *
 * After refactoring, the main function should look like:
 *
 *     int main() {
 *         Computer computer;
 *         computer.startComputer();
 *     }
 */

// Subsystems (Given)
#include <iostream>
#include <string>

class CPU {
public:
    void freeze() { std::cout << "Freezing CPU\n"; }
    void jump(long position) { std::cout << "Jumping to position " << position << "\n"; }
    void execute() { std::cout << "Executing CPU instructions\n"; }
};

class Memory {
public:
    void load(long position, const std::string& data) {
        std::cout << "Loading data '" << data << "' into memory at position " << position << "\n";
    }
};

class HardDrive {
public:
    std::string read(long lba, int size) {
        std::cout << "Reading " << size << " bytes from LBA " << lba << "\n";
        return "OS Bootloader";
    }
};

class Computer { //facade interface

public:
Computer (CPU& cpu, Memory& mem, HardDrive& hd) :cpu(cpu), memory(mem), hd(hd){};

void startComputer(){
	cpu.freeze();
    std::string data = hd.read(100, 20);
    memory.load(0, data);
    cpu.jump(0);
    cpu.execute();
}

private:
	CPU& cpu;
    Memory& memory;
    HardDrive& hd;
};

// Client Code (No Facade Used Yet)
int main() {
	CPU cpu;
    Memory memory;
    HardDrive hd;

	Computer computer(cpu, memory, hd);
	computer.startComputer();

    return 0;
}

/*
 * ✅ TODO:
 * Create a `Computer` class that hides the above complexity.
 * Replace the `main()` code with a simple:
 *
 *     Computer computer;
 *     computer.startComputer();
 *
 * Implement that in the same file below.
 */

