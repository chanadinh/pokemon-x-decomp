/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10808634(undefined4 *param_1,int *param_2,uint *param_3)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = FUN_10873164(*param_1,param_1[2],*param_3 & 0xff);
  if (*param_2 == 0) {
    FUN_108718d0(param_1[0x32],uVar1);
    *param_2 = *param_2 + 1;
  }
  else if ((*param_2 == 1) && (iVar2 = FUN_10871850(param_1[0x32],uVar1), iVar2 != 0)) {
    return 1;
  }
  return 0;
}

