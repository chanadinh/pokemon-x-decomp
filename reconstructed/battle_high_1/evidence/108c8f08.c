/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_108c8f08(int *param_1)

{
  int iVar1;
  
  if ((param_1[3] != 0) &&
     ((iVar1 = (**(code **)(*param_1 + 0x5c))(param_1), iVar1 == 1 ||
      (iVar1 = (**(code **)(*param_1 + 0x5c))(param_1), iVar1 == 3)))) {
    return 1;
  }
  return 0;
}

