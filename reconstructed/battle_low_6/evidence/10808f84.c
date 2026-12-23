/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10808f84(int param_1,int *param_2)

{
  int iVar1;
  
  if (*(int *)(param_1 + 200) == 0) {
    return 1;
  }
  if (*param_2 == 0) {
    FUN_10876308(*(int *)(param_1 + 200),2);
    *param_2 = *param_2 + 1;
  }
  else if ((*param_2 == 1) && (iVar1 = FUN_108762f4(), iVar1 != 0)) {
    return 1;
  }
  return 0;
}

