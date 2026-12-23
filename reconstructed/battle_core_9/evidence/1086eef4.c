/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_1086eef4(int param_1,undefined2 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  undefined4 *puVar3;
  
  if (DAT_108fca00 != '\0') {
    FUN_1086eff8();
  }
  uVar2 = 0;
  do {
    iVar1 = param_1 + uVar2 * 0xc;
    if (*(char *)(iVar1 + 0x27) != -1) {
      puVar3 = *(undefined4 **)(iVar1 + 0x1c);
      if (*(char *)((int)puVar3 + 0x1782) != '\0') {
        FUN_10800394(0,0);
      }
      *(char *)((int)puVar3 + 0x1782) = '\x01';
      *(char *)(puVar3 + 0x5e0) = (char)param_2;
      if (0x1773 < param_4) {
        thunk_FUN_0011e864(0,0);
      }
      *(undefined2 *)(puVar3 + 2) = param_2;
      *(short *)((int)puVar3 + 10) = (short)param_4;
      thunk_FUN_00300ef8(puVar3 + 3,param_3,param_4);
      *puVar3 = 0;
      puVar3[1] = 0;
      *(byte *)((int)puVar3 + 0x1783) = *(byte *)((int)puVar3 + 0x1783) & 0xf0;
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 4);
  return;
}

