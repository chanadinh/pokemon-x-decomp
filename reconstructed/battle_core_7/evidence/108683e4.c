/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_108683e4(int param_1,uint param_2,int param_3,int param_4)

{
  undefined4 unaff_r4;
  undefined4 unaff_r5;
  int iVar1;
  undefined4 unaff_r6;
  int iVar2;
  undefined4 unaff_r7;
  uint uVar3;
  undefined4 unaff_r8;
  
  iVar1 = *(int *)(param_1 + 8);
  if (0x17 < param_2) {
    FUN_10800394(0,0);
  }
  iVar1 = iVar1 + param_2 * 4;
  if (*(int *)(iVar1 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  iVar1 = *(int *)(iVar1 + 0x84);
  if ((*(char *)(iVar1 + 0x171) != '\0') &&
     (uVar3 = (uint)(byte)(*(char *)(iVar1 + 0x171) - 1), uVar3 < 0x18)) {
    iVar2 = *(int *)(param_1 + 8) + uVar3 * 4;
    if (*(int *)(iVar2 + 0x84) == 0) {
      FUN_10800394(0,0,0,param_4,param_4,unaff_r4,unaff_r5,unaff_r6,unaff_r7,unaff_r8);
    }
    iVar2 = *(int *)(iVar2 + 0x84);
    if ((*(uint *)(iVar2 + 0xa0) & 7) != 0) {
      FUN_108695c0(param_1,iVar2,0x21,0);
      *(byte *)(iVar2 + 0x169) = *(byte *)(iVar2 + 0x169) & 0xf7;
      FUN_1086c22c(*(undefined4 *)(param_1 + 0xc),0x1c,*(undefined1 *)(iVar2 + 0x19),3);
      if ((param_4 != 0) && (iVar2 = FUN_1086c2cc(param_1 + 0x120c,uVar3), iVar2 != 10)) {
        iVar2 = *(int *)(param_1 + 8) + uVar3 * 4;
        if (*(int *)(iVar2 + 0x84) == 0) {
          FUN_10800394(0,0);
        }
        iVar2 = *(int *)(iVar2 + 0x84);
        FUN_1086c22c(*(undefined4 *)(param_1 + 0xc),0x38,uVar3,0);
        FUN_1086b5e0(*(undefined4 *)(param_1 + 0xc),0x6a,0x46b,*(undefined1 *)(iVar2 + 0x19),
                     0xffff0000);
      }
    }
    FUN_1086c22c(*(undefined4 *)(param_1 + 0xc),0x29,*(undefined1 *)(iVar1 + 0x19),4,0);
    *(undefined1 *)(iVar1 + 0x171) = 0;
    if ((param_3 != 0) && (iVar2 = FUN_10874420(iVar1,0xd), iVar2 != 0)) {
      FUN_1086c22c(*(undefined4 *)(param_1 + 0xc),0x38,*(undefined1 *)(iVar1 + 0x19),0);
      return;
    }
  }
  return;
}

