/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4
FUN_108c45d0(int param_1,undefined4 param_2,int param_3,undefined4 param_4,uint param_5,int param_6)

{
  int iVar1;
  
  if (((param_3 == 2) && (iVar1 = FUN_1084bfc0(*(undefined1 *)(param_1 + 0x3b)), iVar1 != param_6))
     && ((param_5 < 2 || (param_5 == 2 || param_5 == 3)))) {
    return 1;
  }
  return 0;
}

