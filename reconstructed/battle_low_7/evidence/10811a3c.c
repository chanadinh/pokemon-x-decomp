/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10811a3c(undefined4 *param_1,int *param_2)

{
  int iVar1;
  
  iVar1 = *param_2;
  if (iVar1 == 0) {
    FUN_1086eef4(param_1,0xe,(int)param_1 + 0xa6,4);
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
    *param_1 = &LAB_10811a20;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return 0;
}

