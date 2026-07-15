#ifndef E_A_S_T_INSTRUCTION_SET_H
#define E_A_S_T_INSTRUCTION_SET_H

#include "Core.hpp"

class InstructionSet {
  private:
    AssemblySyntaxType syntax_type;
    auto index;
  public:
    InstructionSet(AssemblySyntaxType s);
    auto GetInstructionSetTable(AssemblySyntaxType ast_override = AssemblySyntaxType::Intel) -> int;
};

#endif