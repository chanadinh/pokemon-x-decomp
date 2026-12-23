/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

bool FUN_10842c30(int *param_1)

{
  int iVar1;
  
  iVar1 = (**(code **)(*param_1 + 0x80))();
  return iVar1 == 0x67 || iVar1 == 0x68;
}

