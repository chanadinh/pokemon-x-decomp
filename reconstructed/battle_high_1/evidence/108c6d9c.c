/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 * FUN_108c6d9c(undefined4 *param_1)

{
  *param_1 = &DAT_108db930;
  if (param_1[5] != 0) {
    thunk_FUN_0013a50c();
    param_1[5] = 0;
  }
  return param_1;
}

