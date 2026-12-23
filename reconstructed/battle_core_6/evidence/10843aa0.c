/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined1 FUN_10843aa0(int param_1)

{
  if (DAT_108fcb84 != 0x1350) {
    DAT_108fcb84 = 0x1350;
  }
  return *(undefined1 *)(*(int *)(param_1 + 400) + 0x224);
}

