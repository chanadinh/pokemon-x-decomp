/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080ff24(int param_1,int *param_2,uint *param_3)

{
  int iVar1;
  
  if (*param_2 == 0) {
    if (param_3[1] != 0) {
      iVar1 = FUN_108707d4(*(undefined4 *)(param_1 + 8),*param_3 & 0xff);
      FUN_10874010(param_1 + 0x1f8,1,0x44);
      FUN_10873fd8(param_1 + 0x1f8,*(undefined1 *)(iVar1 + 0x19));
      FUN_1087405c(*(undefined4 *)(param_1 + 200),param_1 + 0x1f8);
      *param_2 = 1;
      return 0;
    }
  }
  else {
    if (*param_2 != 1) {
      return 1;
    }
    iVar1 = FUN_10874c04(*(undefined4 *)(param_1 + 200));
    if (iVar1 == 0) {
      return 0;
    }
  }
  *param_2 = 2;
  return 0;
}

