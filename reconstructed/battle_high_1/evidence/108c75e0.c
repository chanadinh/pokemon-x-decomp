/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

bool FUN_108c75e0(int *param_1)

{
  byte bVar1;
  
  bVar1 = (**(code **)(*param_1 + 0x110))(param_1);
  return (*(byte *)(param_1[3] + 0x815) & 1) == (bVar1 & 1);
}

