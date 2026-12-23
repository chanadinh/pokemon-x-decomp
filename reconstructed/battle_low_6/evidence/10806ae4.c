/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10806ae4(int param_1,int *param_2,uint *param_3,int param_4)

{
  int iVar1;
  code *pcVar2;
  code *pcVar3;
  
  pcVar2 = FUN_108072e4;
  pcVar3 = *(code **)(param_1 + 0x30);
  if (pcVar3 == FUN_108072e4) {
    param_4 = *(int *)(param_1 + 0x34);
  }
  if (pcVar3 != FUN_108072e4 || param_4 != 0) {
    if (pcVar3 == FUN_108072e4) {
      pcVar2 = *(code **)(param_1 + 0x34);
    }
    if (pcVar3 != FUN_108072e4 || pcVar2 != (code *)0x0) {
      if (*param_2 == 0) {
        FUN_10872438(*(undefined4 *)(param_1 + 200),*param_3 & 0xffff,param_3 + 1);
        *param_2 = *param_2 + 1;
      }
      else if ((*param_2 == 1) && (iVar1 = FUN_10874c04(*(undefined4 *)(param_1 + 200)), iVar1 != 0)
              ) {
        return 1;
      }
      return 0;
    }
  }
  return 1;
}

