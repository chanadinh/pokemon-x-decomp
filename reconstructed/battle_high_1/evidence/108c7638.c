/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

bool FUN_108c7638(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  undefined4 unaff_r4;
  undefined4 in_lr;
  
  uVar1 = (**(code **)(*param_1 + 0x5c))(param_1);
  if (uVar1 < 4) {
    return *(char *)(param_1[3] + uVar1 + 0x84) != '\0';
  }
  FUN_10800394(0,0,0,param_4,unaff_r4,in_lr);
  return true;
}

