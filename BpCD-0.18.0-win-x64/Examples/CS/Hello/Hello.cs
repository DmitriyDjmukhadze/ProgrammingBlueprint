using SuperGlobal = global::BpCDShared.Shared; // BpCD Super Global
internal static class Hello
{
    public static void Main()
    {
        bool Luki = false;
        OnReady("Hello from BpCD!", 2000);
        global::System.Console.WriteLine("Bye bye");
        global::System.Threading.Thread.Sleep(global::System.Math.Max(0, 1000));
        
        int Kiki = 12;
        float nuKi;
        
        nuKi = 13;
        
        if (nuKi == 13)
        {
            Kiki =13;
        }
        else 
        {
            Kiki = 12;
        }
        
        if (Kiki == 12)
        {
            OnReady("Hi There, coding also works", 3000);
        }
        else 
        {
            OnReady("Funny but also works, coding also works", 3000);
        }
    }

    // BpCD Event
    private static void OnReady(string message = "Ready", int waitMs = 1000)
    {
        global::System.Console.WriteLine(message);
        global::System.Threading.Thread.Sleep(global::System.Math.Max(0, waitMs));
        global::System.Console.WriteLine("Done.");
        global::System.Threading.Thread.Sleep(global::System.Math.Max(0, 1000));
        var bpcdResult_8 = global::functions.BpCD_Hello.TestFunctionCS(12, true);
        var bpcdResult_6 = SuperGlobal.Find_Int(bpcdResult_8.Out_Int);
        global::System.Console.WriteLine(bpcdResult_6.OutString);
        global::System.Threading.Thread.Sleep(global::System.Math.Max(0, 3000));
    }
}

namespace functions {
    internal static partial class BpCD_Hello {
        
    }
}

namespace functions {
    internal static partial class BpCD_Hello {
        public struct BpCD_TestFunctionCS_Result { public int Out_Int; }
        internal static BpCD_TestFunctionCS_Result TestFunctionCS(int Test_Int = 0, bool Test_Bool = false) {
            global::System.Console.WriteLine(global::System.Convert.ToString((int)(Test_Int), global::System.Globalization.CultureInfo.InvariantCulture));
            global::System.Console.WriteLine(global::System.Convert.ToString((bool)(Test_Bool), global::System.Globalization.CultureInfo.InvariantCulture));
            global::System.Threading.Thread.Sleep(global::System.Math.Max(0, 1000));
            return new BpCD_TestFunctionCS_Result { Out_Int = Test_Int };
        }
    }
}
