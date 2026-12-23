/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10810c3c(undefined4 param_1,int *param_2)

{
  int iVar1;
  
  iVar1 = *param_2;
  if (iVar1 == 0) {
    FUN_1086eef4(param_1,0x11,0);
    *param_2 = *param_2 + 1;
  }
  else if (iVar1 == 1) {
    iVar1 = FUN_1086ed7c(param_1);
    if (iVar1 != 0) {
      FUN_1086ed04(param_1);
      *param_2 = *param_2 + 1;
    }
  }
  else if (iVar1 == 2) {
    return 1;
  }
  return 0;
}

