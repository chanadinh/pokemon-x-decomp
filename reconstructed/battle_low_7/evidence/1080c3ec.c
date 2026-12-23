/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080c3ec(int param_1,undefined4 param_2,uint *param_3)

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
  if (*(char *)(iVar2 + 0x104) < '\x06') {
    *(char *)(iVar2 + 0x104) = '\x06';
  }
  if (*(char *)(iVar2 + 0x105) < '\x06') {
    *(undefined1 *)(iVar2 + 0x105) = 6;
  }
  if (*(char *)(iVar2 + 0x106) < '\x06') {
    *(undefined1 *)(iVar2 + 0x106) = 6;
  }
  if (*(char *)(iVar2 + 0x107) < '\x06') {
    *(undefined1 *)(iVar2 + 0x107) = 6;
  }
  if (*(char *)(iVar2 + 0x108) < '\x06') {
    *(undefined1 *)(iVar2 + 0x108) = 6;
  }
  if (*(char *)(iVar2 + 0x109) < '\x06') {
    *(undefined1 *)(iVar2 + 0x109) = 6;
  }
  if (*(char *)(iVar2 + 0x10a) < '\x06') {
    *(undefined1 *)(iVar2 + 0x10a) = 6;
  }
  return 1;
}

