/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10808054(undefined4 *param_1,int *param_2,uint *param_3)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  
  if (*param_2 == 0) {
    uVar1 = *param_3;
    iVar2 = param_1[2];
    if (0x17 < (uVar1 & 0xff)) {
      FUN_10800394(0,0);
    }
    iVar2 = iVar2 + (uVar1 & 0xff) * 4;
    if (*(int *)(iVar2 + 0x84) == 0) {
      FUN_10800394(0,0);
    }
    uVar1 = param_3[1];
    uVar6 = *(undefined4 *)(iVar2 + 0x84);
    iVar2 = param_1[2];
    if (0x17 < (uVar1 & 0xff)) {
      FUN_10800394(0,0);
    }
    iVar2 = iVar2 + (uVar1 & 0xff) * 4;
    if (*(int *)(iVar2 + 0x84) == 0) {
      FUN_10800394(0,0);
    }
    uVar5 = *param_1;
    uVar4 = *(undefined4 *)(iVar2 + 0x84);
    iVar2 = FUN_10873164(uVar5,param_1[2],*param_3 & 0xff);
    if (iVar2 == 10) {
      uVar5 = 0xff;
    }
    else {
      uVar5 = FUN_10872954(uVar5,iVar2);
    }
    uVar3 = *param_1;
    iVar2 = FUN_10873164(uVar3,param_1[2],param_3[1] & 0xff);
    if (iVar2 == 10) {
      uVar3 = 0xff;
    }
    else {
      uVar3 = FUN_10872954(uVar3,iVar2);
    }
    FUN_1082a720(uVar6,uVar4);
    FUN_1083b110(param_1[0x32],uVar5,uVar3);
    *param_2 = *param_2 + 1;
  }
  else if ((*param_2 == 1) && (iVar2 = FUN_108399ec(param_1[0x32]), iVar2 != 0)) {
    return 1;
  }
  return 0;
}

