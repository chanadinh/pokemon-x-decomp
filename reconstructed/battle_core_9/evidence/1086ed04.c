/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_1086ed04(int param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  char *pcVar4;
  
  uVar3 = 0;
  do {
    iVar2 = param_1 + uVar3 * 0xc;
    if (*(char *)(iVar2 + 0x27) != -1) {
      iVar2 = *(int *)(iVar2 + 0x1c);
      pcVar4 = (char *)(iVar2 + 0x1782);
      cVar1 = *pcVar4;
      if (cVar1 != '\0' && cVar1 != '\x04') {
        FUN_10800394(0,0);
      }
      *pcVar4 = '\0';
      if ((*(byte *)(iVar2 + 0x1783) & 0xf0) != 0) {
        FUN_1086eff8();
      }
    }
    uVar3 = uVar3 + 1;
  } while (uVar3 < 4);
  return;
}

