/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_108c6d64(undefined4 *param_1)

{
  *param_1 = &DAT_108db930;
  if (param_1[5] != 0) {
    thunk_FUN_0013a50c();
    param_1[5] = 0;
  }
  thunk_FUN_002ff520(param_1);
  return;
}

