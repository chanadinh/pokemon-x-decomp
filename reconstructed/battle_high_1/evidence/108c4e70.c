/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4
FUN_108c4e70(int param_1,undefined4 param_2,int param_3,undefined4 param_4,undefined4 param_5,
            undefined4 param_6)

{
  int iVar1;
  undefined4 uVar2;
  
  if (((param_3 == 5) && (iVar1 = FUN_1084c5a8(*(undefined1 *)(param_1 + 0x3b),param_6), iVar1 == 0)
      ) && (iVar1 = thunk_FUN_0039f0bc(param_5), iVar1 != 0)) {
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

