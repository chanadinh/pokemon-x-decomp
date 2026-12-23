/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

bool FUN_10874f4c(int param_1)

{
  if (DAT_108fcb84 != 0x89a) {
    DAT_108fcb84 = 0x89a;
  }
  return *(char *)(*(int *)(param_1 + 400) + 0x93) == '\0';
}

