/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10808584(int param_1,undefined4 param_2,uint *param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  uVar2 = *param_3;
  iVar4 = *(int *)(param_1 + 8);
  if (0x17 < (uVar2 & 0xff)) {
    FUN_10800394(0,0);
  }
  iVar4 = iVar4 + (uVar2 & 0xff) * 4;
  if (*(int *)(iVar4 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  iVar4 = *(int *)(iVar4 + 0x84);
  uVar3 = param_3[2];
  uVar2 = param_3[1] & 0xffff;
  if (uVar2 < 6) {
    uVar1 = 1;
    do {
      *(undefined4 *)(iVar4 + uVar1 * 4 + 0x1c) = 0;
      *(undefined1 *)(iVar4 + uVar1 + 0xb4) = 0;
      if ((uVar1 & 0xffff) == 2) {
        *(undefined4 *)(iVar4 + 0x40) = 0;
        *(undefined1 *)(iVar4 + 0xbd) = 0;
      }
      uVar1 = uVar1 + 1;
    } while (uVar1 < 6);
  }
  *(uint *)(iVar4 + uVar2 * 4 + 0x1c) = uVar3;
  *(undefined1 *)(iVar4 + uVar2 + 0xb4) = 0;
  return 1;
}

