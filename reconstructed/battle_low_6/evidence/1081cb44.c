/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_1081cb44(int param_1,uint param_2,uint param_3,undefined4 param_4,undefined4 param_5)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = *(int *)(param_1 + 8);
  if (0x17 < param_2) {
    FUN_10800394(0,0);
  }
  iVar1 = iVar1 + param_2 * 4;
  if (*(int *)(iVar1 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  uVar2 = *(undefined4 *)(iVar1 + 0x84);
  iVar1 = *(int *)(param_1 + 8);
  if (0x17 < param_3) {
    FUN_10800394(0,0);
  }
  iVar1 = iVar1 + param_3 * 4;
  if (*(int *)(iVar1 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  FUN_1081edc4(param_1,uVar2,*(undefined4 *)(iVar1 + 0x84),param_4,param_5);
  return;
}

