/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10872188(int param_1)

{
  if (DAT_108fcb84 != 0xf96) {
    DAT_108fcb84 = 0xf96;
  }
  *(undefined1 *)(param_1 + 0x740) = 0;
  *(undefined4 *)(param_1 + 0x6b8) = 0;
  return;
}

