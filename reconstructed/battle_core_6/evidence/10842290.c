/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10842290(int param_1)

{
  if (DAT_108fcb84 != 0x14f8) {
    DAT_108fcb84 = 0x14f8;
  }
  *(undefined4 *)(param_1 + 0x6b4) = 0;
  *(undefined4 *)(param_1 + 0x6b8) = 0;
  *(undefined4 *)(param_1 + 0x6bc) = 0;
  *(undefined1 *)(param_1 + 0x875) = 0;
  *(undefined1 *)(param_1 + 0x874) = 0;
  return;
}

