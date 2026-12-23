/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

uint FUN_1084aa9c(int param_1)

{
  return (*(byte *)(param_1 + 0x1b) & 0x40) >> 6;
}

