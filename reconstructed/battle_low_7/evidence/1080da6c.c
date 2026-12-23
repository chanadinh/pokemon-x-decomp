/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080da6c(int param_1,undefined4 param_2,uint *param_3)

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
  iVar2 = *(int *)(iVar2 + 0x84) + 0x166;
  uVar1 = (param_3[1] & 0xff) >> 3;
  *(byte *)(iVar2 + uVar1) = *(byte *)(iVar2 + uVar1) & ~(byte)(1 << (param_3[1] & 7));
  return 1;
}

