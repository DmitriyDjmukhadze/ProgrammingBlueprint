namespace BpCDShared
{
    public static class Shared
    {
    
        public struct BpCD_Find_Int_Result { public string OutString; }
        public static BpCD_Find_Int_Result Find_Int(int Get_Int = 0) {
            return new BpCD_Find_Int_Result { OutString = global::System.Convert.ToString((int)(Get_Int), global::System.Globalization.CultureInfo.InvariantCulture) };
        }
    }
}
