/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10806f70(undefined4 *param_1,int *param_2,uint *param_3)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  
  if (*param_2 == 0) {
    uVar1 = FUN_10873164(*param_1,param_1[2],*param_3 & 0xff);
    FUN_1083b268(param_1[0x32],uVar1);
    *param_2 = *param_2 + 1;
  }
  else if ((*param_2 == 1) && (iVar2 = FUN_10839bb0(param_1[0x32]), iVar2 != 0)) {
    uVar3 = *param_3;
    iVar2 = param_1[2];
    if (0x17 < (uVar3 & 0xff)) {
      FUN_10800394(0,0);
    }
    iVar2 = iVar2 + (uVar3 & 0xff) * 4;
    if (*(int *)(iVar2 + 0x84) == 0) {
      FUN_10800394(0,0);
    }
    FUN_108721b4(*(undefined4 *)(iVar2 + 0x84));
    return 1;
  }
  return 0;
}

