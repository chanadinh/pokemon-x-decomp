/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080c9ac(undefined4 *param_1,int *param_2,uint *param_3)

{
  int iVar1;
  undefined4 uVar2;
  code *pcVar3;
  uint uVar4;
  bool bVar5;
  
  if (*param_2 == 0) {
    uVar4 = *param_3 & 0xff;
    uVar2 = FUN_10873164(*param_1,param_1[2],uVar4);
    iVar1 = param_1[2];
    if (0x17 < uVar4) {
      FUN_10800394(0,0);
    }
    iVar1 = iVar1 + uVar4 * 4;
    if (*(int *)(iVar1 + 0x84) == 0) {
      FUN_10800394(0,0);
    }
    pcVar3 = (code *)param_1[0xc];
    iVar1 = *(int *)(iVar1 + 0x84);
    bVar5 = pcVar3 == FUN_108072e4;
    if (bVar5) {
      pcVar3 = (code *)param_1[0xd];
    }
    *(byte *)(iVar1 + 0x1b) = *(byte *)(iVar1 + 0x1b) & 0xbf;
    *(undefined4 *)(iVar1 + 4) = 0;
    FUN_1083f078(param_1[0x32],uVar2,bVar5 && pcVar3 == (code *)0x0);
  }
  else {
    if (*param_2 != 1) {
      return 1;
    }
    iVar1 = FUN_1083e628(param_1[0x32]);
    if (iVar1 == 0) {
      return 0;
    }
  }
  *param_2 = *param_2 + 1;
  return 0;
}

