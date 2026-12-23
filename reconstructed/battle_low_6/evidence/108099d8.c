/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_108099d8(int param_1,undefined4 param_2,uint *param_3)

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
  *(undefined1 *)(iVar2 + 0x104) = 6;
  *(undefined1 *)(iVar2 + 0x105) = 6;
  *(undefined1 *)(iVar2 + 0x106) = 6;
  *(undefined1 *)(iVar2 + 0x107) = 6;
  *(undefined1 *)(iVar2 + 0x108) = 6;
  *(undefined1 *)(iVar2 + 0x109) = 6;
  *(undefined1 *)(iVar2 + 0x10a) = 6;
  return 1;
}

