/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

uint FUN_108c7924(int param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = *(byte *)(param_1 + 0x815) & 1 ^ 1;
  if (param_2 != 0) {
    uVar2 = uVar3 + (param_2 & 1) * 2;
    iVar1 = FUN_10870368(param_1,uVar2);
    if (iVar1 != 0) {
      uVar3 = uVar2;
    }
  }
  return uVar3;
}

