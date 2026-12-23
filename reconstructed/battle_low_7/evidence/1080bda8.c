/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080bda8(undefined4 *param_1,int *param_2,uint *param_3)

{
  code *pcVar1;
  undefined4 uVar2;
  int iVar3;
  bool bVar4;
  
  pcVar1 = (code *)param_1[0xc];
  bVar4 = pcVar1 == FUN_108072e4;
  if (bVar4) {
    pcVar1 = (code *)param_1[0xd];
  }
  if (!bVar4 || pcVar1 != (code *)0x0) {
    if (*param_2 == 0) {
      uVar2 = FUN_10873164(*param_1,param_1[2],*param_3 & 0xff);
      FUN_10874a94(param_1[0x32],1,uVar2);
      *param_2 = *param_2 + 1;
    }
    else if ((*param_2 == 1) && (iVar3 = FUN_10874a74(param_1[0x32]), iVar3 != 0)) {
      return 1;
    }
    return 0;
  }
  return 1;
}

