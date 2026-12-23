/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10807a4c(undefined4 *param_1,int *param_2,uint *param_3)

{
  undefined4 uVar1;
  int iVar2;
  code *pcVar3;
  bool bVar4;
  
  uVar1 = FUN_10873164(*param_1,param_1[2],*param_3 & 0xff);
  if (*param_2 == 0) {
    pcVar3 = (code *)param_1[0xc];
    bVar4 = pcVar3 == FUN_108072e4;
    if (bVar4) {
      pcVar3 = (code *)param_1[0xd];
    }
    if (bVar4 && pcVar3 == (code *)0x0) {
      return 1;
    }
    FUN_10871ed8(param_1[0x32],uVar1,1);
  }
  else {
    if (*param_2 != 1) {
      return 1;
    }
    iVar2 = FUN_10871e3c(param_1[0x32],uVar1);
    if (iVar2 == 0) {
      return 0;
    }
    if ((*param_3 & 0xff) < 0x18) {
      *(undefined1 *)((int)&DAT_10b07a8e + (*param_3 & 0xff)) = 1;
    }
    else {
      FUN_10800394(0,0);
    }
  }
  *param_2 = *param_2 + 1;
  return 0;
}

