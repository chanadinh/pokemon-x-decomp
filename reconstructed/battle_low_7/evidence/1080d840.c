/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080d840(undefined4 *param_1,int *param_2,uint *param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = *param_2;
  if (iVar1 == 0) {
    uVar2 = FUN_10873164(*param_1,param_1[2],*param_3 & 0xff);
    FUN_10872188(param_1[0x32],uVar2);
    *param_2 = *param_2 + 1;
  }
  else if (iVar1 == 1) {
    iVar1 = FUN_10872050(param_1[0x32]);
    if (iVar1 != 0) {
      FUN_108723b8(param_1[0x32],100,param_3);
      *param_2 = *param_2 + 1;
    }
  }
  else if ((iVar1 == 2) && (iVar1 = FUN_10874c04(param_1[0x32]), iVar1 != 0)) {
    return 1;
  }
  return 0;
}

