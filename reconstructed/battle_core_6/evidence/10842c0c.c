/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

bool FUN_10842c0c(int *param_1)

{
  int iVar1;
  
  iVar1 = (**(code **)(*param_1 + 0x80))();
  return iVar1 == 0xa0 || iVar1 == 0xa1;
}

