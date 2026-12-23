/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_108098e4(undefined4 *param_1,uint param_2,uint *param_3)

{
  uint uVar1;
  uint extraout_r1;
  uint extraout_r1_00;
  int iVar2;
  undefined4 uVar3;
  undefined4 local_20;
  undefined2 local_1c;
  
  uVar1 = *param_3;
  iVar2 = param_1[2];
  if (0x17 < (uVar1 & 0xff)) {
    FUN_10800394(0,0);
    param_2 = extraout_r1;
  }
  iVar2 = iVar2 + (uVar1 & 0xff) * 4;
  if (*(int *)(iVar2 + 0x84) == 0) {
    FUN_10800394(0,0);
    param_2 = extraout_r1_00;
  }
  uVar1 = param_3[1];
  uVar3 = *(undefined4 *)(iVar2 + 0x84);
  if (uVar1 != 0x1f) {
    param_2 = param_3[2];
  }
  if (uVar1 == 0x1f || param_2 == 0) {
    FUN_108c76b0(*param_1,uVar3,0);
  }
  else {
    iVar2 = param_1[2];
    if (0x17 < (uVar1 & 0xff)) {
      FUN_10800394(0,0);
    }
    iVar2 = iVar2 + (uVar1 & 0xff) * 4;
    if (*(int *)(iVar2 + 0x84) == 0) {
      FUN_10800394(0,0);
    }
    local_20 = *(undefined4 *)(iVar2 + 0x84);
    local_1c = (undefined2)param_3[2];
    FUN_108c76b0(*param_1,uVar3,&local_20);
  }
  return 1;
}

