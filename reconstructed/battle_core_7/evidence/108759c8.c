/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_108759c8(int param_1,float *param_2)

{
  int iVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar4 = *param_2;
  fVar3 = param_2[1];
  fVar2 = param_2[2];
  if (fVar4 < 0.0) {
    fVar4 = -fVar4;
    *(undefined1 *)(*(int *)(param_1 + 0x2ac) + 500) = 1;
  }
  iVar1 = *(int *)(param_1 + 0x2ac);
  *(float *)(iVar1 + 0x1e4) = fVar4;
  *(float *)(iVar1 + 0x1e8) = fVar3;
  *(float *)(iVar1 + 0x1ec) = fVar2;
  return;
}

