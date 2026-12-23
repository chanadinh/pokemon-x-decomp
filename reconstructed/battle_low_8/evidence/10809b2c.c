/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10809b2c(int param_1,undefined4 param_2,uint *param_3)

{
  uint uVar1;
  byte bVar2;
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
  *(undefined2 *)(iVar3 + 0x166) = 0;
  *(undefined1 *)(iVar3 + 0x168) = 0;
  if (*(ushort *)(iVar3 + 0x158) < 9999) {
    *(ushort *)(iVar3 + 0x158) = *(ushort *)(iVar3 + 0x158) + 1;
  }
  bVar2 = *(char *)(iVar3 + 0x205) + 1;
  *(byte *)(iVar3 + 0x205) = bVar2;
  if (2 < bVar2) {
    *(undefined1 *)(iVar3 + 0x205) = 0;
  }
  *(undefined1 *)((uint)*(byte *)(iVar3 + 0x205) + iVar3 + 0x202) = 0;
  if (*(char *)(iVar3 + 0x20c) != '\x1f') {
    *(undefined1 *)(iVar3 + 0x20c) = 0x1f;
    *(undefined2 *)(iVar3 + 0x20a) = 0;
  }
  return 1;
}

