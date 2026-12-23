/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080c020(int param_1,int *param_2)

{
  int iVar1;
  
  if (*param_2 == 0) {
    FUN_1083e800(*(undefined4 *)(param_1 + 200));
    *param_2 = *param_2 + 1;
  }
  else if ((*param_2 == 1) && (iVar1 = FUN_1083c984(*(undefined4 *)(param_1 + 200)), iVar1 != 0)) {
    return 1;
  }
  return 0;
}

