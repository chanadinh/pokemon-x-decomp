/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080ed7c(int param_1,int *param_2,uint *param_3)

{
  code *pcVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  bool bVar5;
  
  iVar2 = *param_2;
  uVar4 = *param_3 & 0xff;
  if (iVar2 == 0) {
    uVar3 = param_3[1];
    iVar2 = *(int *)(param_1 + 0x40);
    *(char *)(iVar2 + 1) = (char)*param_3;
    *(uint *)(iVar2 + 4) = uVar3 & 0xffff;
    if (uVar4 < 5) {
      FUN_1083c2d4(*(undefined4 *)(param_1 + 200),uVar4);
    }
    pcVar1 = *(code **)(param_1 + 0x30);
    bVar5 = pcVar1 == FUN_108072e4;
    if (bVar5) {
      pcVar1 = *(code **)(param_1 + 0x34);
    }
    if (bVar5 && pcVar1 == (code *)0x0) {
      return 1;
    }
  }
  else {
    if (iVar2 != 1) {
      if (iVar2 != 2) {
        return 0;
      }
      iVar2 = FUN_10874c04(*(undefined4 *)(param_1 + 200));
      if (iVar2 == 0) {
        return 0;
      }
      return 1;
    }
    iVar2 = FUN_10842074(*(undefined4 *)(param_1 + 200));
    if (iVar2 == 0) {
      return 0;
    }
    FUN_108723b8(*(undefined4 *)(param_1 + 200),*(undefined2 *)(&DAT_108d1ca0 + uVar4 * 4),0);
  }
  *param_2 = *param_2 + 1;
  return 0;
}

