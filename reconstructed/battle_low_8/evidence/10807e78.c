/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

int FUN_10807e78(int param_1)

{
  byte bVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  
  if (*(int *)(param_1 + 200) == 0) {
    piVar3 = *(int **)(param_1 + 0x1c) + *(byte *)(param_1 + 0x90) + 2;
    iVar2 = *piVar3;
    if ((*(byte *)(**(int **)(param_1 + 0x1c) + iVar2) & 0x7f) >> 4 == 2) {
      *piVar3 = iVar2 + 1;
    }
    return 1;
  }
  iVar2 = FUN_10807138(param_1);
  if (iVar2 != 0) {
    piVar3 = *(int **)(param_1 + 0x1c) + *(byte *)(param_1 + 0x90) + 2;
    iVar4 = *piVar3;
    bVar1 = *(byte *)(**(int **)(param_1 + 0x1c) + iVar4);
    if (((bVar1 & 0x7f) >> 4 == 2) && (*piVar3 = iVar4 + 1, (char)bVar1 < '\0')) {
      *(byte *)(param_1 + 0x22) = *(byte *)(param_1 + 0x22) | 8;
    }
  }
  return iVar2;
}

