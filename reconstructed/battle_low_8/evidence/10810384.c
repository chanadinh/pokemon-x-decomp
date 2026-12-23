/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10810384(int *param_1,int *param_2,uint *param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = *param_2;
  if (iVar1 == 0) {
    if (*(char *)(*(int *)(*param_1 + 0x10) + 0xb0) == '\0') {
      uVar2 = FUN_10872954(*param_1,*param_3 & 0xff);
      FUN_10843a1c(param_1[0x32],uVar2,param_3[1] & 0xffff);
      iVar1 = *param_2 + 1;
    }
    else {
      iVar1 = 2;
    }
    *param_2 = iVar1;
  }
  else {
    if (iVar1 == 1) {
      iVar1 = FUN_10844d48(param_1[0x32]);
      if (iVar1 != 0) {
        return 0;
      }
    }
    else {
      if (iVar1 != 2) {
        if (iVar1 != 3) {
          return 0;
        }
        iVar1 = FUN_10874c04(param_1[0x32]);
        if (iVar1 == 0) {
          return 0;
        }
        return 1;
      }
      FUN_10874010(param_1 + 0x7e,1,0x45);
      FUN_1087405c(param_1[0x32],param_1 + 0x7e);
    }
    *param_2 = *param_2 + 1;
  }
  return 0;
}

