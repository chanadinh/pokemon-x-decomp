/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10808708(int *param_1,int *param_2)

{
  undefined1 uVar1;
  int iVar2;
  int *piVar3;
  
  iVar2 = *param_2;
  if (iVar2 == 0) {
    if (((*(uint *)(*(int *)(*param_1 + 0x10) + 0xa8) & 0x200) == 0) &&
       (iVar2 = FUN_108717dc(), iVar2 != 0)) {
      piVar3 = param_1 + 0x7e;
      uVar1 = *(undefined1 *)(*param_1 + 0x815);
      FUN_10874010(piVar3,1,0x3d);
      FUN_10873fd8(piVar3,uVar1);
      FUN_10873fd8(piVar3,iVar2);
      FUN_1087405c(param_1[0x32],param_1 + 0x7e);
    }
    *param_2 = *param_2 + 1;
  }
  else if (iVar2 != 1) {
    if (iVar2 != 2) {
      return 0;
    }
    iVar2 = FUN_10871590(param_1);
    if (iVar2 != 0) {
      return 1;
    }
    return 0;
  }
  iVar2 = FUN_10874c04(param_1[0x32]);
  if (iVar2 != 0) {
    FUN_10871718(param_1);
    iVar2 = FUN_1087168c(param_1);
    if (iVar2 == 0) {
      return 1;
    }
    *param_2 = *param_2 + 1;
  }
  return 0;
}

