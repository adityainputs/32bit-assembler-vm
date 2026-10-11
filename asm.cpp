// Name: Aditya Kumar
//Roll Number: 2501CS19
//email: aditya_2501cs19@iitp.ac.in
// Declaration of Authorship: I, Aditya Kumar, declare that this code is my own original work.
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <unordered_map>
#include <cstdio> // For snprintf

using namespace std;

// The Instruction Table
unordered_map<string, int> opcodes = {
    {"data", -1}, {"ldc", 0}, {"adc", 1}, {"ldl", 2}, {"stl", 3}, 
    {"ldnl", 4}, {"stnl", 5}, {"add", 6}, {"sub", 7}, {"shl", 8}, 
    {"shr", 9}, {"adj", 10}, {"a2sp", 11}, {"sp2a", 12}, 
    {"call", 13}, {"return", 14}, {"brz", 15}, {"brlz", 16}, 
    {"br", 17}, {"HALT", 18}, {"mul", 19}, {"div", 20}
};

unordered_map<string, int> symbolTable;


int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: asm.exe <filename.asm>" << endl;
        return 1;
    }


    string inputFilename = argv[1];
    ifstream infile(inputFilename);
    if (!infile.is_open()) {
        cout << "Error opening file." << endl;
        return 1;
    }


    // ---  the Output Files ---
    // Chop the ".asm" off the end to get the base name (e.g., "test4")
    string baseName = inputFilename.substr(0, inputFilename.find_last_of('.'));
    

    // Open the Listing File as standard text
    ofstream listFile(baseName + ".lst");
    
    // Open the Object File in strict BINARY mode
    ofstream binFile(baseName + ".o", ios::binary);
    // -------------------------------------------------

    string line;
    int pc = 0; 

    // ==========================================
    // PASS 1: SCAN FOR LABELS
    // ==========================================
    cout << "--- STARTING PASS 1 ---" << endl;

    while (getline(infile, line)) {
        size_t comment_pos = line.find(';');
        if (comment_pos != string::npos) {
            line = line.substr(0, comment_pos);
        }

        // Bug Fix: Force space after colon
        size_t colon_pos = line.find(':');
        if (colon_pos != string::npos) {
            line.insert(colon_pos + 1, " ");
        }

        stringstream ss(line);
        string token;
        
        if (!(ss >> token)) continue; 

        if (token.back() == ':') {
            string labelName = token.substr(0, token.size() - 1);
            
            // If the label is on a line by itself
            if (!(ss >> token)) {
                if (symbolTable.count(labelName)) cout << "ERROR: Duplicate label '" << labelName << "'" << endl;
                else symbolTable[labelName] = pc;
                continue; 
            }

            // --- SET LOGIC ---
            if (token == "SET") {
                string valStr;
                if (ss >> valStr) {
                    if (symbolTable.count(labelName)) {
                        cout << "ERROR: Duplicate label '" << labelName << "'" << endl;
                    } else {
                        // Assign the exact number to the label, not the PC
                        symbolTable[labelName] = strtol(valStr.c_str(), NULL, 0);
                    }
                }
                continue; // CRITICAL: Skip pc++ because SET takes up no memory!
            }
            // -----------------------
            
            // Standard instruction after a label
            if (symbolTable.count(labelName)) {
                cout << "ERROR: Duplicate label '" << labelName << "'" << endl;
            } else {
                symbolTable[labelName] = pc;
            }
        } else if (token == "SET") {
            continue; // Ignore SET if someone types it without a label
        }
        pc++; 
    }

    cout << "Pass 1 Complete! Total instructions: " << pc << endl;

    // ==========================================
    // PASS 2: CODE GENERATION
    // ==========================================
    cout << "\n--- STARTING PASS 2 ---" << endl;

    infile.clear();
    infile.seekg(0, ios::beg);
    pc = 0; 

    while (getline(infile, line)) {
        
        // Save a clean copy of the original line for the .lst file
        string original_line = line;

        size_t comment_pos = line.find(';');
        if (comment_pos != string::npos) {
            line = line.substr(0, comment_pos);
        }

        size_t colon_pos = line.find(':');
        if (colon_pos != string::npos) {
            line.insert(colon_pos + 1, " ");
        }

        stringstream ss(line);
        string token;
        if (!(ss >> token)) continue; 

        if (token.back() == ':') {
            if (!(ss >> token)) continue; 
        }
        if (token == "SET") {
            continue; 
        }
        if (opcodes.find(token) == opcodes.end()) {
            cout << "ERROR: Unknown mnemonic '" << token << "' at address " << pc << endl;
            continue;
        }
        
        int opcode = opcodes[token];
        int operand_value = 0;
        string operand_str = "";

        if (ss >> operand_str) {
            if (symbolTable.count(operand_str)) {
                operand_value = symbolTable[operand_str]; 
                if (opcode == 13 || opcode == 15 || opcode == 16 || opcode == 17) {
                    operand_value = operand_value - (pc + 1);
                }
            } else {
                char* end;
                operand_value = strtol(operand_str.c_str(), &end, 0);
                
                // If 'end' doesn't reach the end of the word, it means the word wasn't a number!
                // Therefore, it must be an undefined label.
                if (*end != '\0') {
                    cout << "ERROR: Undefined label or invalid number '" << operand_str << "' at line " << pc << endl;
                    continue; 
                }
            }
        }

        // Pack the 32-bit integer
        // Pack the 32-bit integer
        int32_t instruction;
        if (token == "data") {
            instruction = operand_value; // Raw data doesn't get bit-shifted!
        } else {
            instruction = ((operand_value & 0xFFFFFF) << 8) | (opcode & 0xFF);
        }
        
        // --- NEW Write to files ---
        
        // 1. Write formatted text to the .lst file
        char buffer[100];
        snprintf(buffer, sizeof(buffer), "%08X %08X %s", pc, instruction, original_line.c_str());
        listFile << buffer << endl;

        // 2. Write raw binary bits to the .o file
        binFile.write(reinterpret_cast<const char*>(&instruction), sizeof(int32_t));
        
        // ---------------------------------------

        printf("Address: %04X | Hex: %08X | Instruction: %s %s\n", pc, instruction, token.c_str(), operand_str.c_str());
        pc++; 
    }

    infile.close();
    listFile.close();
    binFile.close();
    cout << "\nSUCCESS: Generated .lst and .o files!" << endl;
    
    return 0;
}