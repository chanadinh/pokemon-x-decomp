/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined2 FUN_108c9b28(int *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *param_1;
  while( true ) {
    iVar1 = iVar1 + -1;
    if (iVar1 < 0) {
      iVar1 = 399;
    }
    if ((*param_1 == iVar1) || ((short)param_1[iVar1 * 2 + 2] == 0)) break;
    if ((*(char *)((int)param_1 + iVar1 * 8 + 0xb) != '\0') && (param_1[iVar1 * 2 + 1] == param_2))
    {
      return (short)param_1[iVar1 * 2 + 2];
    }
  }
  return 0;
}

