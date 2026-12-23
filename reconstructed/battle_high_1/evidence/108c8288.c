/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

uint FUN_108c8288(int param_1)

{
  uint uVar1;
  
  uVar1 = FUN_1086f7c8();
  if (*(char *)(*(int *)(param_1 + 0x10) + 1) == '\x03') {
    uVar1 = uVar1 + 2 & 0xff;
  }
  return uVar1;
}

