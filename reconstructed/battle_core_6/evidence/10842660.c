/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10842660(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  if (DAT_108fcb84 != 0x712) {
    DAT_108fcb84 = 0x712;
  }
  *(undefined4 *)(param_1 + 0x6c0) = param_3;
  *(undefined4 *)(param_1 + 0x6b8) = 0;
  *(undefined4 *)(param_1 + 0x754) = param_2;
  *(undefined4 *)(param_1 + 0x758) = param_4;
  *(char *)(*(int *)(param_1 + 400) + 0x40) = (char)param_3;
  *(undefined1 *)(param_1 + 0x25e) = 0;
  return;
}

