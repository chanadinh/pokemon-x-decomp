/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080fdb0(undefined4 *param_1,int *param_2,uint *param_3)

{
  code *pcVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  bool bVar5;
  
  pcVar1 = (code *)param_1[0xc];
  bVar5 = pcVar1 == FUN_108072e4;
  if (bVar5) {
    pcVar1 = (code *)param_1[0xd];
  }
  if (bVar5 && pcVar1 == (code *)0x0) {
    return 1;
  }
  iVar2 = FUN_10873164(*param_1,param_1[2],*param_3 & 0xff);
  if (*param_2 == 0) {
    if (iVar2 == 10) {
      return 1;
    }
    FUN_108707d4(param_1[2],iVar2);
    iVar3 = FUN_1087198c();
    if (iVar3 == 0) {
      return 1;
    }
    uVar4 = FUN_10872954(*param_1,iVar2);
    if (param_3[1] == 1 || param_3[1] == 2) {
      FUN_10872524(param_1[0x32],uVar4,0x278);
    }
    if (param_3[1] == 0 || param_3[1] == 2) {
      FUN_10872524(param_1[0x32],uVar4,0x275);
    }
  }
  else {
    if (*param_2 != 1) {
      return 1;
    }
    iVar2 = FUN_108724b8(param_1[0x32]);
    if (iVar2 == 0) {
      return 0;
    }
  }
  *param_2 = *param_2 + 1;
  return 0;
}

