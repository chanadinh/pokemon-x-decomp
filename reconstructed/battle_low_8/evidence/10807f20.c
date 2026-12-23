/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10807f20(undefined4 *param_1,int *param_2,uint *param_3)

{
  uint uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  
  if (*param_2 == 0) {
    uVar7 = param_3[1];
    uVar8 = param_3[2];
    uVar10 = *param_3 & 0xff;
    uVar1 = FUN_10871b10(*param_1,uVar7 & 0xff);
    uVar2 = FUN_10871b10(*param_1,uVar8 & 0xff);
    uVar3 = FUN_10872954(*param_1,uVar7 & 0xff);
    uVar4 = FUN_10872954(*param_1,uVar8 & 0xff);
    iVar6 = param_1[2];
    if (3 < uVar10) {
      FUN_10800394(0,0);
    }
    iVar6 = iVar6 + uVar10 * 0x1c;
    iVar9 = iVar6 + 4;
    if (*(byte *)(iVar6 + 0x1c) <= uVar1) {
      FUN_10800394(0,0);
    }
    if (*(byte *)(iVar6 + 0x1c) <= uVar2) {
      FUN_10800394(0,0);
    }
    uVar5 = *(undefined4 *)(iVar9 + uVar1 * 4);
    *(undefined4 *)(iVar9 + uVar1 * 4) = *(undefined4 *)(iVar9 + uVar2 * 4);
    *(undefined4 *)(iVar9 + uVar2 * 4) = uVar5;
    FUN_10871a58(param_1[0x32],uVar10,uVar3,uVar4,uVar1,uVar2);
    *param_2 = *param_2 + 1;
  }
  else if ((*param_2 == 1) && (iVar6 = FUN_10871a28(param_1[0x32]), iVar6 != 0)) {
    return 1;
  }
  return 0;
}

