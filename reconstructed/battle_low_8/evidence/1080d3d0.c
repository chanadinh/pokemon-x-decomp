/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080d3d0(int param_1,int *param_2)

{
  int iVar1;
  
  iVar1 = *param_2;
  if (iVar1 == 0) {
    FUN_10874dd4(*(undefined4 *)(param_1 + 200));
  }
  else {
    if (iVar1 == 1) {
      iVar1 = FUN_10874c7c(*(undefined4 *)(param_1 + 200));
    }
    else {
      if (iVar1 == 2) {
        FUN_10874010(param_1 + 0x1f8,1,0xbd);
        FUN_1087405c(*(undefined4 *)(param_1 + 200),param_1 + 0x1f8);
        goto LAB_1080d414;
      }
      if (iVar1 != 3) {
        return 1;
      }
      iVar1 = FUN_10874c04(*(undefined4 *)(param_1 + 200));
    }
    if (iVar1 == 0) {
      return 0;
    }
  }
LAB_1080d414:
  *param_2 = *param_2 + 1;
  return 0;
}

