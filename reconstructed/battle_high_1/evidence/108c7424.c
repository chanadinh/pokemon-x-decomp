/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

int FUN_108c7424(void)

{
  int iVar1;
  
  iVar1 = thunk_FUN_0014eb04();
  return **(int **)(iVar1 + 0x1c) + 0x129a8;
}

