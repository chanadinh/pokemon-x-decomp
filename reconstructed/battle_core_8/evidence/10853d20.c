/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10853d20(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  float fVar5;
  
  iVar3 = DAT_108f8334;
  iVar1 = thunk_FUN_00497c60(param_1);
  iVar2 = thunk_FUN_0049774c(param_1);
  uVar4 = *(undefined8 *)(iVar1 + 0x28);
  fVar5 = *(float *)(iVar1 + 0x30);
  while (iVar1 = *(int *)(iVar1 + 0xc), iVar1 != 0 && iVar1 != *(int *)(iVar2 + 0x10)) {
    uVar4 = CONCAT44((float)((ulonglong)uVar4 >> 0x20) + *(float *)(iVar1 + 0x2c),
                     (float)uVar4 + *(float *)(iVar1 + 0x28));
    fVar5 = fVar5 + *(float *)(iVar1 + 0x30);
  }
  iVar3 = thunk_FUN_004977b0(*(undefined4 *)(iVar3 + 0xc),0);
  *(int *)(iVar3 + 0x28) = (int)uVar4;
  *(int *)(iVar3 + 0x2c) = (int)((ulonglong)uVar4 >> 0x20);
  *(float *)(iVar3 + 0x30) = fVar5;
  *(byte *)(iVar3 + 0xb7) = *(byte *)(iVar3 + 0xb7) & 0xcf;
  return;
}

