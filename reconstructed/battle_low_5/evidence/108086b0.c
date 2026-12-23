/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_108086b0(int param_1,int *param_2)

{
  int iVar1;
  
  if (*param_2 == 0) {
    FUN_10876308(*(undefined4 *)(param_1 + 200),2);
    *param_2 = *param_2 + 1;
  }
  else if ((*param_2 == 1) && (iVar1 = FUN_108762f4(*(undefined4 *)(param_1 + 200)), iVar1 != 0)) {
    return 1;
  }
  return 0;
}

