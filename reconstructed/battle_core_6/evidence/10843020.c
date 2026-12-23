/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

uint FUN_10843020(int param_1)

{
  if (DAT_108fcb84 != 0x1341) {
    DAT_108fcb84 = 0x1341;
  }
  return *(uint *)(*(int *)(param_1 + 400) + 0x220) & 0xffff;
}

