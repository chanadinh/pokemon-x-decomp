/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10808810(int *param_1,int *param_2,uint *param_3)

{
  undefined4 uVar1;
  int iVar2;
  code *pcVar3;
  bool bVar4;
  
  uVar1 = FUN_10873164(*param_1,param_1[2],*param_3 & 0xff);
  iVar2 = *param_2;
  if (iVar2 == 0) {
    pcVar3 = (code *)param_1[0xc];
    bVar4 = pcVar3 == FUN_108072e4;
    if (bVar4) {
      pcVar3 = (code *)param_1[0xd];
    }
    if ((!bVar4 || pcVar3 != (code *)0x0) && ((*(byte *)(*param_1 + 0x81c) & 4) != 0)) {
      if (param_3[1] == 0) {
        FUN_1083b9f0(param_1[0x32],uVar1);
        iVar2 = *param_2 + 2;
      }
      else {
        FUN_1083c770();
        iVar2 = *param_2 + 1;
      }
      *param_2 = iVar2;
      return 0;
    }
  }
  else {
    if (iVar2 == 1) {
      iVar2 = FUN_1083c424(param_1[0x32],uVar1);
    }
    else {
      if (iVar2 != 2) {
        return 0;
      }
      iVar2 = FUN_1083b17c(param_1[0x32],uVar1);
    }
    if (iVar2 == 0) {
      return 0;
    }
  }
  return 1;
}

