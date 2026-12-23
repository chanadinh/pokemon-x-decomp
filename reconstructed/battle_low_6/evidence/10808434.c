/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10808434(int param_1,undefined4 param_2,uint *param_3)

{
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = *param_3;
  iVar3 = *(int *)(param_1 + 8);
  if (0x17 < (uVar2 & 0xff)) {
    FUN_10800394(0,0);
  }
  iVar3 = iVar3 + (uVar2 & 0xff) * 4;
  if (*(int *)(iVar3 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  puVar1 = *(undefined4 **)(iVar3 + 0x84);
  if ((param_3[1] & 0xffff) < (uint)*(ushort *)(puVar1 + 4)) {
    *(ushort *)(puVar1 + 4) = *(ushort *)(puVar1 + 4) - (short)param_3[1];
  }
  else {
    *(undefined2 *)(puVar1 + 4) = 0;
    thunk_FUN_0039cbe0(*puVar1);
  }
  return 1;
}

