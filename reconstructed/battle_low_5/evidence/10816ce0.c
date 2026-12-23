/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4
FUN_10816ce0(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = thunk_FUN_00122920(0x18ac,*param_1,param_3,param_4,param_4);
  uVar2 = 0;
  if (iVar1 != 0) {
    uVar2 = FUN_1086d6f8(iVar1,param_1,param_1 + 10,param_1 + 0x10a,*param_1);
  }
  param_1[0x208] = uVar2;
  *(undefined1 *)((int)param_1 + 0x817) = 1;
  return 1;
}

