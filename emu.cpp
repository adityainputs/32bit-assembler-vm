// Name: Aditya Kumar
//Roll Number: 2501CS19
//email: aditya_2501cs19@iitp.ac.in
// Declaration of Authorship: I, Aditya Kumar, declare that this code is my own original work.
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
   
// ==========================================
    // 3. THE CPU EXECUTION LOOP
    // ==========================================
    cout << "\n--- STARTING CPU EXECUTION ---" << endl;
    
    bool isHalted = false;
    int instructions_executed = 0;

    while (!isHalted) {
        // 1. FETCH
        int32_t inst = memory[PC];
        
        // 2. DECODE
        int opcode = inst & 0xFF; //the bottom 8 bits
        
        //  automatically preserves the negative sign when shifting signed integers!
        int value = inst >> 8;    // Shift the top 24 bits down 

        // 3. EXECUTE
        PC++; // Implicitly advance the bookmark BEFORE executing
        instructions_executed++;

        switch (opcode) {
            case 0: B = A; A = value; break;                           // ldc
            case 1: A = A + value; break;                              // adc
            case 2: B = A; A = memory[SP + value]; break;              // ldl
            case 3: memory[SP + value] = A; A = B; break;              // stl
            case 4: A = memory[A + value]; break;                      // ldnl
            case 5: memory[A + value] = B; break;                      // stnl
            case 6: A = B + A; break;                                  // add
            case 7: A = B - A; break;                                  // sub
            case 8: A = B << A; break;                                 // shl
            case 9: A = B >> A; break;                                 // shr
            case 10: SP = SP + value; break;                           // adj
            case 11: SP = A; A = B; break;                             // a2sp
            case 12: B = A; A = SP; break;                             // sp2a
            case 13: B = A; A = PC; PC = PC + value; break;            // call
            case 14: PC = A; A = B; break;                             // return
            case 15: if (A == 0) PC = PC + value; break;               // brz
            case 16: if (A < 0) PC = PC + value; break;                // brlz
            case 17: PC = PC + value; break;                           // br
            case 18: isHalted = true; break;                           // HALT
            
            //  mul and div instructions
            case 19: A = B * A; break;                                 // mul
            case 20:                                                   // div
                if (A == 0) {
                    cout << "HARDWARE FAULT: Division by zero at PC " << PC - 1 << endl;
                    isHalted = true;
                } else {
                    A = B / A;
                }
                break;
                
            default:
                cout << "HARDWARE FAULT: Unknown Opcode " << opcode << " at PC " << PC - 1 << endl;
                isHalted = true;
                break;
        }
    }

    // Print the final CPU state to see the results of the math
    cout << "\n--- EXECUTION HALTED ---" << endl;
    cout << "Total Instructions Run: " << instructions_executed << endl;
    printf("Register A:  %d (Hex: %08X)\n", A, A);
    printf("Register B:  %d (Hex: %08X)\n", B, B);
    printf("Register PC: %d (Hex: %08X)\n", PC, PC);
    printf("Register SP: %d (Hex: %08X)\n", SP, SP);
    
    /*
    cout << "\n--- FINAL MEMORY STATE (Sorted Array) ---" << endl;
    // Our array is located at addresses 75 through 79 (0x004B to 0x004F)
    for (int i = 75; i <= 79; i++) {
        printf("RAM[%04X]: %10d (Hex: %08X)\n", i, memory[i], memory[i]);
    }
        */
       cout << "\n--- FINAL MEMORY DUMP ---" << endl;
    // 'address' is the total number of memory slots the program takes up.
    // This safely prints the exact memory footprint of any program after it finishes running.
    for (int i = 0; i < address; i++) {
        printf("RAM[%04X]: %08X\n", i, memory[i]);
    }
    
    
    return 0;
}


