#include "Super Global/SuperGlobal.hpp" // BpCD Super Global
#include <chrono>
#include <cstdio>
#include <string>
#include <thread>

namespace functions {
    struct BpCD_FInd_Test_1_Result { float Result; };
    // BpCD Pure
    static BpCD_FInd_Test_1_Result FInd_Test_1(int Int_Parameter = 0, bool Bool_Parameter = false) {
        if (Bool_Parameter) {
            return BpCD_FInd_Test_1_Result { static_cast<float>(static_cast<int>((Int_Parameter + 10))) };
        } else {
            return BpCD_FInd_Test_1_Result { static_cast<float>(static_cast<int>((Int_Parameter - 10))) };
        }
    }
}

namespace functions {
    
}
static bool GlobalTest = false;

namespace functions {
    static void TestFunction( int num1 = 12, bool Test = true, std::string AnotherTest = "Test" ) {
        std::puts(std::string("Function Works").c_str());
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        if ((num1 == 12)) {
            std::puts(std::string("Num works").c_str());
        } else {
            std::puts(std::string("Num does not works").c_str());
        }
        if (Test) {
            std::puts(std::string("Bool work").c_str());
        } else {
            std::puts(std::string("Bool does not works").c_str());
        }
    }
}

// BpCD Event
static void OnReady(std::string message = "Ready", int waitMs = 1000)
{
    std::puts(std::string(message).c_str());
    std::this_thread::sleep_for(std::chrono::milliseconds(waitMs));
    std::puts(std::string("Done.").c_str());
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
}

int main()
{
    OnReady("Hello from BpCD!", 2000);
    GlobalTest = true;
    if (GlobalTest) {
    
        std::puts(std::string("Global Works").c_str());
    } else {
    
        std::puts(std::string("Global failed").c_str());
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    functions::TestFunction(12, true);
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    GlobalTest = true;
    auto bpcdResult_12 = SuperGlobal::FindBool(GlobalTest);
    std::puts(std::string(bpcdResult_12.OutString).c_str());
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    std::puts(std::string(std::to_string(static_cast<float>(functions::FInd_Test_1((5), (false)).Result))).c_str());
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    std::puts(std::string(std::to_string(static_cast<float>(functions::FInd_Test_1((5), (true)).Result))).c_str());
    std::this_thread::sleep_for(std::chrono::milliseconds(3000));
}
