#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <unordered_map>

using namespace std;

// The Instruction Table (Mnemonic -> Opcode)
unordered_map<string, int> opcodes = {
    {"data", -1}, {"ldc", 0}, {"adc", 1}, {"ldl", 2}, {"stl", 3}, 
    {"ldnl", 4}, {"stnl", 5}, {"add", 6}, {"sub", 7}, {"shl", 8}, 
    {"shr", 9}, {"adj", 10}, {"a2sp", 11}, {"sp2a", 12}, 
    {"call", 13}, {"return", 14}, {"brz", 15}, {"brlz", 16}, 
    {"br", 17}, {"HALT", 18}, {"mul", 19}, {"div", 20}
};

// The Symbol Table: Maps a label name to its memory address
unordered_map<string, int> symbolTable;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: asm.exe <filename.asm>" << endl;
        return 1;
    }

    ifstream infile(argv[1]);
    if (!infile.is_open()) {
        cout << "Error opening file." << endl;
        return 1;
    }

    string line;
    int pc = 0; // Program Counter starts at memory address 0

    // ==========================================
    // PASS 1: SCAN FOR LABELS
    // ==========================================
    cout << "--- STARTING PASS 1 ---" << endl;

    while (getline(infile, line)) {
        // 1. Strip Comments
        size_t comment_pos = line.find(';');
        if (comment_pos != string::npos) {
            line = line.substr(0, comment_pos);
        }
        // Ensure there is a space after any colon so labels parse correctly
        size_t colon_pos = line.find(':');
        if (colon_pos != string::npos) {
            line.insert(colon_pos + 1, " ");
        }

        // 2. Tokenize the line
        stringstream ss(line);
        string token;
        
        if (!(ss >> token)) continue; // Skip empty lines

        // 3. Check if the first word is a label
        if (token.back() == ':') {
            string labelName = token.substr(0, token.size() - 1);
            
            // Diagnose duplicate labels
            if (symbolTable.count(labelName)) {
                cout << "ERROR: Duplicate label definition '" << labelName << "'" << endl;
            } else {
                symbolTable[labelName] = pc;
            }
            
            if (!(ss >> token)) continue; 
        }

        pc++; 
    }
  
    cout << "Pass 1 Complete! Total instructions: " << pc << endl;

    // ==========================================
    // PASS 2: CODE GENERATION
    // ==========================================
    cout << "\n--- STARTING PASS 2 ---" << endl;

    // 1. Rewind the file back to the beginning
    infile.clear();
    infile.seekg(0, ios::beg);
    pc = 0; // Reset Program Counter for Pass 2

    while (getline(infile, line)) {
        
        size_t comment_pos = line.find(';');
        if (comment_pos != string::npos) {
            line = line.substr(0, comment_pos);
        }
        // Ensure there is a space after any colon so labels parse correctly
        size_t colon_pos = line.find(':');
        if (colon_pos != string::npos) {
            line.insert(colon_pos + 1, " ");
        }
        stringstream ss(line);
        string token;
        if (!(ss >> token)) continue; 

        // 2. Ignore the label if there is one
        if (token.back() == ':') {
            if (!(ss >> token)) continue; 
        }

        // 3. Look up the opcode
        if (opcodes.find(token) == opcodes.end()) {
            cout << "ERROR: Unknown mnemonic '" << token << "' at address " << pc << endl;
            continue;
        }
        


        int opcode = opcodes[token];
        int operand_value = 0;
        string operand_str = "";

        // 4. Parse the operand if it exists
        if (ss >> operand_str) {
            if (symbolTable.count(operand_str)) {
                operand_value = symbolTable[operand_str]; 
                
                // Branch instructions use relative offsets
                if (opcode == 13 || opcode == 15 || opcode == 16 || opcode == 17) {
                    operand_value = operand_value - (pc + 1);
                }
            } else {
                // Convert string to integer (handles dec, hex, octal)
                operand_value = strtol(operand_str.c_str(), nullptr, 0);
            }
        }
        
        // 5. Pack the 32-bit integer
        int32_t instruction = ((operand_value & 0xFFFFFF) << 8) | (opcode & 0xFF);
        
        // Print it out in formatted Hexadecimal
        printf("Address: %04X | Hex: %08X | Instruction: %s %s\n", pc, instruction, token.c_str(), operand_str.c_str());

        pc++; 
    }

    // Close the file at the very end
    infile.close();
    return 0;
}