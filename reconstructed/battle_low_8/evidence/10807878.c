/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10807878(int param_1,undefined4 param_2,uint *param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  uVar1 = *param_3;
  iVar3 = *(int *)(param_1 + 8);
  if (0x17 < (uVar1 & 0xff)) {
    FUN_10800394(0,0);
  }
  iVar3 = iVar3 + (uVar1 & 0xff) * 4;
  if (*(int *)(iVar3 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  iVar3 = *(int *)(iVar3 + 0x84);
  uVar1 = param_3[1];
  uVar2 = param_3[2];
  if (3 < (uVar1 & 0xff)) {
    FUN_10800394(0,0);
  }
  iVar3 = iVar3 + (uVar1 & 0xff) * 0xe;
  uVar1 = (uint)*(byte *)(iVar3 + 0x11e) + (uVar2 & 0xff);
  *(char *)(iVar3 + 0x11e) = (char)uVar1;
  if ((uint)*(byte *)(iVar3 + 0x11f) < (uVar1 & 0xff)) {
    *(byte *)(iVar3 + 0x11e) = *(byte *)(iVar3 + 0x11f);
  }
  if (*(char *)(iVar3 + 0x122) != '\0') {
    *(undefined1 *)(iVar3 + 0x118) = *(undefined1 *)(iVar3 + 0x11e);
  }
  return 1;
}

