/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080f3fc(int param_1,undefined4 param_2,uint *param_3)

{
  FUN_1086f878(*(undefined4 *)(param_1 + 0x40),*param_3 & 0xff,param_3[1] & 0xff);
  return 1;
}

