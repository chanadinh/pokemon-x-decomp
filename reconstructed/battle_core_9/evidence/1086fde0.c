/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1086fde0(int param_1,uint param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  if (*(byte *)(param_1 + 9) == param_2) {
    uVar1 = 0;
  }
  else {
    if (*(int *)(param_1 + 0x29c) != 0) {
      if (*(int *)(param_1 + 0x34) != 0) {
        FUN_1084d1c8();
        *(undefined4 *)(param_1 + 0x34) = 0;
      }
      FUN_1086fd30(param_1,10);
    }
    if (param_2 != 0) {
      if (*(byte *)(param_1 + 8) == param_2) {
        param_3 = 1;
      }
      FUN_108712c0(param_1,10,param_3,param_2);
    }
    uVar1 = 1;
    *(char *)(param_1 + 9) = (char)param_2;
  }
  return uVar1;
}

