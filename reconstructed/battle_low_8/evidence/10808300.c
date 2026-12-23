/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10808300(int *param_1,int *param_2,uint *param_3)

{
  undefined4 uVar1;
  int iVar2;
  code *pcVar3;
  bool bVar4;
  
  uVar1 = FUN_10873164(*param_1,param_1[2],*param_3 & 0xff);
  uVar1 = FUN_10872954(*param_1,uVar1);
  if (*param_2 == 0) {
    pcVar3 = (code *)param_1[0xc];
    bVar4 = pcVar3 == FUN_108072e4;
    if (bVar4) {
      pcVar3 = (code *)param_1[0xd];
    }
    if ((!bVar4 || pcVar3 != (code *)0x0) && ((*(byte *)(*param_1 + 0x81c) & 4) != 0)) {
      FUN_1083f2b4(param_1[0x32],uVar1);
      *param_2 = *param_2 + 1;
      return 0;
    }
  }
  else if ((*param_2 != 1) || (iVar2 = FUN_108749bc(param_1[0x32],uVar1), iVar2 == 0)) {
    return 0;
  }
  return 1;
}

