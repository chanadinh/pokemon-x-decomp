/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080e8b0(int param_1,undefined4 param_2,uint *param_3)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = *param_3;
  iVar2 = *(int *)(param_1 + 8);
  if (0x17 < (uVar1 & 0xff)) {
    FUN_10800394(0,0);
  }
  iVar2 = iVar2 + (uVar1 & 0xff) * 4;
  if (*(int *)(iVar2 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  iVar2 = *(int *)(iVar2 + 0x84);
  uVar1 = param_3[1];
  if (*(short *)(iVar2 + 0x208) != 0) {
    FUN_10800394(0,0);
  }
  *(short *)(iVar2 + 0x208) = (short)uVar1;
  FUN_1086fd8c(iVar2,8);
  return 1;
}

