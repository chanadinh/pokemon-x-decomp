/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_108c8760(int *param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = (**(code **)(*param_1 + 0x98))(param_1);
  cVar1 = '\0';
  if (iVar2 != 0) {
    cVar1 = *(char *)((int)param_1 + 0x4e);
  }
  if ((iVar2 != 0 && cVar1 != '\0') && (*(char *)((int)param_1 + 0x15a) != '\0')) {
    uVar3 = 1;
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}

