/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

bool FUN_108c758c(int param_1,int param_2)

{
  return *(int *)(param_1 + param_2 * 0x38 + 0x838) == 0;
}

