/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_108410c8(int param_1)

{
  if (DAT_108fcb84 != 0xb4a) {
    DAT_108fcb84 = 0xb4a;
  }
  *(undefined1 *)(param_1 + 0x742) = 1;
  return;
}

