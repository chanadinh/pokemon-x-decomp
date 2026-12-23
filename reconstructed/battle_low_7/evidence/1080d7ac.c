/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080d7ac(undefined4 *param_1,int *param_2,uint *param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  if (*param_2 == 0) {
    uVar2 = *param_1;
    iVar1 = FUN_10873164(uVar2,param_1[2],*param_3 & 0xff);
    if (iVar1 == 10) {
      uVar2 = 0xff;
    }
    else {
      uVar2 = FUN_10872954(uVar2,iVar1);
    }
    FUN_1083e3dc(param_1[0x32],uVar2,param_3[1] == 0);
    *param_2 = *param_2 + 1;
  }
  else if (*param_2 == 1) {
    return 1;
  }
  return 0;
}

