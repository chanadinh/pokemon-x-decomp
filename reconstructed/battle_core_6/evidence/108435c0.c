/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined1 FUN_108435c0(int param_1)

{
  if (DAT_108fcb84 != 0x1358) {
    DAT_108fcb84 = 0x1358;
  }
  return *(undefined1 *)(*(int *)(param_1 + 400) + 0x225);
}

