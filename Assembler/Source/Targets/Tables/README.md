<h1 align="center">/Assembler/Source/Targets/Tables</h1>
Header files in this directory contain prewritten `std::map`s containing instruction sets for
various types of processor architectures that (or in the future) might be compatible with
Envy.

## Format

***Filename***
```
<architecture>-<platform>-<toolchain>
```

e.g. x86_64-linux-fasm, arm64-xnu-as

1.  `<architecture>`: **architecture for the instruction set** (e.g. x86_64, arm64, i686 etc)
2.  `<platform>`: **platform for the instruction set** (e.g. windows, linux, xnu etc)
    **Note on `<platform>`**
    *Platform may mean nothing in Assembly, but in Envy it is required so the assembler can
    generate or make use of platform specific system calls properly.*
3.  `<toolchain>`: **toolchain (or assembler) for the instruction set** (e.g. as, fasm, nasm etc)


***Code***
```cpp
// Filename: envy_assemblyTable-x86_64-linux-fasm.hpp

using Instruction = std::string;
using InsName = InstructionName;

// variable name could be anything 
std::map<InstructionName, Instruction> instructionTable =
  {
    {InsName::Move, "mov"},
    {InsName::Halt, "hlt"},
    /* ... */
  }
```