/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080cc30(undefined4 param_1,undefined4 param_2,uint *param_3)

{
  if ((param_3[1] & 0xff) < 10 && (*param_3 & 0xff) < 5) {
    (&DAT_10b07aa6)[(param_3[1] & 0xff) + (*param_3 & 0xff) * 10] = 0;
  }
  else {
    FUN_10800394(0,0);
  }
  return 1;
}

