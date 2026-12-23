/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

bool FUN_108c8e4c(int param_1,uint param_2)

{
  uint uVar1;
  code *pcVar2;
  int iVar3;
  
  if (5 < param_2) {
    FUN_10800394(0,0);
  }
  iVar3 = param_2 * 5 + param_1;
  if (*(char *)(iVar3 + 8) == '\0') {
    pcVar2 = *(code **)(**(int **)(param_1 + 4) + 0x94);
  }
  else {
    pcVar2 = *(code **)(**(int **)(param_1 + 4) + 0x98);
  }
  uVar1 = (*pcVar2)();
  return *(byte *)(iVar3 + 10) < uVar1;
}

