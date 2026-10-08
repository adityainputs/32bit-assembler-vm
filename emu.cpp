#include <iostream>
#include <fstream>
#include <vector>
#include <cstdio>

using namespace std;

// ==========================================
// 1. VIRTUAL HARDWARE COMPONENTS
// ==========================================

// Virtual RAM: A large array to hold instructions and data
// We use a vector to safely allocate millions of addresses without crashing.
vector<int32_t> memory(1 << 24, 0); 

// CPU Registers
int32_t A = 0;  // Accumulator (Primary math pocket)
int32_t B = 0;  // Secondary pocket
int32_t PC = 0; // Program Counter (Current memory address)
int32_t SP = 0; // Stack Pointer (Used for function calls)



int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: emu.exe <filename.o>" << endl;
        return 1;
    }

    // ==========================================
    // 2. THE BOOTLOADER (Loading the .o file)
    // ==========================================
    
    ifstream binFile(argv[1], ios::binary);
    if (!binFile.is_open()) {
        cout << "Error: Could not open file " << argv[1] << endl;
        return 1;
    }


    int32_t instruction;
    int address = 0;
    
    cout << "--- LOADING VIRTUAL MEMORY ---" << endl;
    
    // Read the file exactly 32 bits (4 bytes) at a time
    while (binFile.read(reinterpret_cast<char*>(&instruction), sizeof(int32_t))) {
        memory[address] = instruction; // Store it in virtual RAM
        
        // Print what we just loaded to prove it worked
        printf("RAM[%04X]: %08X\n", address, memory[address]);
        
        address++; // Move to the next memory slot
    }
    binFile.close();


    cout << "\nSUCCESS: Loaded " << address << " instructions into memory." << endl;
    cout << "--- CPU HALTED (Execution engine not built yet) ---" << endl;

    return 0;
}


