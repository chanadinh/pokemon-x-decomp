/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

bool FUN_108c8f94(int *param_1)

{
  int iVar1;
  
  iVar1 = (**(code **)(*param_1 + 0x60))();
  return iVar1 != 4;
}

