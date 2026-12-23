/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10880250(int param_1)

{
  char cVar1;
  char cVar2;
  int iVar3;
  bool bVar4;
  
  cVar1 = *(char *)(param_1 + 0x19);
  for (iVar3 = DAT_108fca60; iVar3 != 0; iVar3 = *(int *)(iVar3 + 4)) {
    cVar2 = *(char *)(iVar3 + 0x3b);
    bVar4 = cVar2 == cVar1;
    if (bVar4) {
      cVar2 = *(char *)(iVar3 + 0x10);
    }
    if (bVar4 && cVar2 == '\x05') {
      *(uint *)(iVar3 + 0x18) = *(uint *)(iVar3 + 0x18) | 0x40000000;
    }
  }
  return;
}

