/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

uint FUN_108c924c(int *param_1,uint param_2)

{
  int iVar1;
  
  if ((param_1[3] == 0) || (iVar1 = (**(code **)(*param_1 + 0x54))(), iVar1 == 0)) {
    param_2 = param_2 & 1;
  }
  return param_2;
}

