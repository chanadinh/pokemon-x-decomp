/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080979c(undefined4 *param_1,int *param_2,uint *param_3)

{
  undefined4 uVar1;
  
  if (*param_2 == 0) {
    uVar1 = FUN_10873164(*param_1,param_1[2],*param_3 & 0xff);
    uVar1 = FUN_10872954(*param_1,uVar1);
    FUN_10843538(param_1[0x32],param_3[1] & 0xff,uVar1);
    *param_2 = *param_2 + 1;
  }
  else if (*param_2 == 1) {
    return 1;
  }
  return 0;
}

