#pragma once
#include <string>

namespace SuperGlobal
{

    struct BpCD_FindInt_Result { std::string IntInString; };
    inline BpCD_FindInt_Result FindInt(int GetInt = 0) {
        return BpCD_FindInt_Result { std::to_string(static_cast<int>(GetInt)) };
    }

    struct BpCD_FindBool_Result { std::string OutString; };
    inline BpCD_FindBool_Result FindBool(bool GetBool = false) {
        return BpCD_FindBool_Result { std::string((GetBool) ? "True" : "False") };
    }

    

    

    inline int MainInt = 12;
}
