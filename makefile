# Makefile for IITPSx Assembler and Emulator (C++)

CXX = g++
CXXFLAGS = -std=c++11 -Wall -pedantic

all: asm emu

asm: asm.cpp
	$(CXX) $(CXXFLAGS) asm.cpp -o asm

emu: emu.cpp
	$(CXX) $(CXXFLAGS) emu.cpp -o emu

clean:
	rm -f asm emu asm.exe emu.exe