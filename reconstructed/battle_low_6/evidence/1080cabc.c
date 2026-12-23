/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080cabc(int param_1,undefined4 param_2,uint *param_3)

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
  uVar1 = 1;
  do {
    *(undefined4 *)(iVar2 + uVar1 * 4 + 0x1c) = 0;
    *(undefined1 *)(iVar2 + uVar1 + 0xb4) = 0;
    if ((uVar1 & 0xffff) == 2) {
      *(undefined4 *)(iVar2 + 0x40) = 0;
      *(undefined1 *)(iVar2 + 0xbd) = 0;
    }
    uVar1 = uVar1 + 1;
  } while (uVar1 < 6);
  return 1;
}

