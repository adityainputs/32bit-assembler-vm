#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <unordered_map>

using namespace std;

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

    cout << "--- STARTING PASS 1 ---" << endl;

    // PASS 1: Scan for labels and build the Symbol Table
    while (getline(infile, line)) {
        
        // 1. Strip Comments
        size_t comment_pos = line.find(';');
        if (comment_pos != string::npos) {
            line = line.substr(0, comment_pos);
        }

        // 2. Tokenize the line
        stringstream ss(line);
        string token;
        
        // If the line is empty, skip it
        if (!(ss >> token)) {
            continue; 
        }

        // 3. Check if the first word is a label (ends with ':')
        if (token.back() == ':') {
            // Remove the ':' to get the actual name
            string labelName = token.substr(0, token.size() - 1);
            
            
            
            // PROJECT REQUIREMENT: Diagnose duplicate labels
            if (symbolTable.count(labelName)) {
                cout << "ERROR: Duplicate label definition '" << labelName << "'" << endl;
            } else {
                symbolTable[labelName] = pc;
                cout << "Mapped Label: " << labelName << " -> Address " << pc << endl;
            }
            
            // A label can be on a line by itself. 
            // If there is NO instruction after it on the same line, skip to the next line.
            if (!(ss >> token)) {
                continue; 
            }
             
        }

        // 4. If the code reaches here, 'token' holds a mnemonic (like ldc, add)
        // Every valid instruction takes up exactly 1 memory address.
        pc++; 
    }
    
    infile.close();
    cout << "Pass 1 Complete! Total instructions: " << pc << endl;
    
    return 0;
}