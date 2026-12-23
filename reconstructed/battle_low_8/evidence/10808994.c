/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10808994(int param_1,undefined4 param_2,int param_3)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  
  iVar6 = *(int *)(param_1 + 8);
  uVar2 = *(uint *)(param_1 + 0x120) & 0xff;
  uVar4 = *(uint *)(param_1 + 0x124) & 0xff;
  uVar5 = *(uint *)(param_1 + 0x128) & 0xff;
  if (3 < uVar2) {
    FUN_10800394(0,0);
  }
  iVar6 = iVar6 + uVar2 * 0x1c;
  iVar3 = iVar6 + 4;
  if (uVar4 != uVar5) {
    if (*(byte *)(iVar6 + 0x1c) <= uVar4) {
      FUN_10800394(0,0);
    }
    if (*(byte *)(iVar6 + 0x1c) <= uVar5) {
      FUN_10800394(0,0);
    }
    uVar1 = *(undefined4 *)(iVar3 + uVar4 * 4);
    *(undefined4 *)(iVar3 + uVar4 * 4) = *(undefined4 *)(iVar3 + uVar5 * 4);
    *(undefined4 *)(iVar3 + uVar5 * 4) = uVar1;
  }
  uVar2 = *(uint *)(param_3 + 0xc);
  if (uVar4 < *(byte *)(iVar6 + 0x1c)) {
    iVar6 = *(int *)(iVar3 + uVar4 * 4);
  }
  else {
    iVar6 = 0;
  }
  if (0x270e < (uVar2 & 0xffff)) {
    FUN_10800394(0,0);
  }
  *(short *)(iVar6 + 0x15a) = (short)uVar2;
  *(undefined2 *)(iVar6 + 0x158) = 0;
  *(byte *)(iVar6 + 0x1b) = *(byte *)(iVar6 + 0x1b) | 0x80;
  thunk_FUN_0015e914(iVar6 + 0x172,0x90);
  *(undefined2 *)(iVar6 + 0x202) = 0;
  *(undefined1 *)(iVar6 + 0x204) = 0;
  *(undefined1 *)(iVar6 + 0x205) = 0;
  *(undefined1 *)(iVar6 + 0x206) = 0;
  FUN_1082a8bc(iVar6);
  return 1;
}

