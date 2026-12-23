/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

int FUN_1085fa68(int *param_1)

{
  int iVar1;
  
  iVar1 = param_1[1];
  if ((iVar1 == 0) || ((*(byte *)((int)param_1 + 0x1b) & 0x40) == 0)) {
    iVar1 = *param_1;
  }
  return iVar1;
}

