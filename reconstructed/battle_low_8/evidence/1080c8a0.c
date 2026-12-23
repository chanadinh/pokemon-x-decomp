/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080c8a0(int *param_1,int *param_2,uint *param_3)

{
  undefined4 uVar1;
  int iVar2;
  code *pcVar3;
  bool bVar4;
  
  uVar1 = FUN_10872954(*param_1,*param_3 & 0xff);
  if (*param_2 == 0) {
    pcVar3 = (code *)param_1[0xc];
    bVar4 = pcVar3 == FUN_108072e4;
    if (bVar4) {
      pcVar3 = (code *)param_1[0xd];
    }
    if ((!bVar4 || pcVar3 != (code *)0x0) &&
       (((*(byte *)(*param_1 + 0x81c) & 4) != 0 ||
        (iVar2 = FUN_1086fe6c(param_3[1] & 0xffff,&DAT_108d2482,0x17), iVar2 == 0)))) {
      FUN_10872524(param_1[0x32],uVar1,param_3[1] & 0xffff);
      *param_2 = *param_2 + 1;
      return 0;
    }
  }
  else {
    iVar2 = FUN_108724b8(param_1[0x32]);
    if (iVar2 == 0) {
      return 0;
    }
  }
  return 1;
}

