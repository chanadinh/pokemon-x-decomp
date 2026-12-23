/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080b088(int param_1,undefined4 param_2,uint *param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  bool bVar4;
  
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
  uVar1 = (uint)*(byte *)(iVar3 + 0x100);
  uVar2 = param_3[1] & 0xff;
  bVar4 = uVar1 != uVar2;
  if (bVar4) {
    uVar1 = (uint)*(byte *)(iVar3 + 0x101);
  }
  if (bVar4 && uVar1 != uVar2) {
    *(char *)(iVar3 + 0x102) = (char)param_3[1];
  }
  return 1;
}

