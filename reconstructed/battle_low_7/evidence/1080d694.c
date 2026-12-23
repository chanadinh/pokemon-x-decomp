/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080d694(int param_1,int *param_2,uint *param_3)

{
  int iVar1;
  code *pcVar2;
  bool bVar3;
  
  if (*param_2 == 0) {
    pcVar2 = *(code **)(param_1 + 0x30);
    bVar3 = pcVar2 == FUN_108072e4;
    if (bVar3) {
      pcVar2 = *(code **)(param_1 + 0x34);
    }
    if (!bVar3 || pcVar2 != (code *)0x0) {
      FUN_108395d8(*(undefined4 *)(param_1 + 200),*param_3 & 0xffff);
      *param_2 = *param_2 + 1;
      return 0;
    }
  }
  else {
    iVar1 = FUN_10839818(*(undefined4 *)(param_1 + 200));
    if (iVar1 == 0) {
      return 0;
    }
  }
  return 1;
}

