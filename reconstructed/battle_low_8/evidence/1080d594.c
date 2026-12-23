/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080d594(int param_1,int *param_2,uint *param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  
  iVar1 = *param_2;
  if (iVar1 == 0) {
    uVar2 = *param_3 & 0xff;
    if (uVar2 == 1) {
      uVar3 = 0x5c;
    }
    else if (uVar2 == 2) {
      uVar3 = 0x5d;
    }
    else if (uVar2 == 3) {
      uVar3 = 0x5f;
    }
    else {
      if (uVar2 != 4) {
        FUN_10800394(0,0);
        return 1;
      }
      uVar3 = 0x5e;
    }
    FUN_108723b8(*(undefined4 *)(param_1 + 200),uVar3,0);
    *param_2 = *param_2 + 1;
  }
  else if (iVar1 == 1) {
    iVar1 = FUN_10874c04(*(undefined4 *)(param_1 + 200));
    if (iVar1 != 0) {
      FUN_1083c2d4(*(undefined4 *)(param_1 + 200),0);
      *param_2 = *param_2 + 1;
    }
  }
  else if ((iVar1 == 2) && (iVar1 = FUN_10842074(*(undefined4 *)(param_1 + 200)), iVar1 != 0)) {
    iVar1 = *(int *)(param_1 + 0x40);
    *(undefined1 *)(iVar1 + 1) = 0;
    *(undefined4 *)(iVar1 + 4) = 0;
    return 1;
  }
  return 0;
}

