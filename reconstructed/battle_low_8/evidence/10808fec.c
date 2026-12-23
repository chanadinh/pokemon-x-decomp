/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10808fec(undefined4 *param_1,int *param_2)

{
  int iVar1;
  
  iVar1 = *param_2;
  if (iVar1 == 0) {
    FUN_10874010(param_1 + 0x7e,1,0x38);
    FUN_10873fd8(param_1 + 0x7e,*(undefined1 *)(param_1 + 0x24));
    FUN_1087405c(param_1[0x32],param_1 + 0x7e);
  }
  else if (iVar1 == 1) {
    iVar1 = FUN_10874c04(param_1[0x32]);
    if (iVar1 == 0) {
      return 0;
    }
    iVar1 = FUN_10871440(*param_1);
    if (iVar1 != 0) {
      FUN_10874010(param_1 + 0x7e,1,0x39);
      FUN_10873fd8(param_1 + 0x7e,*(undefined1 *)(param_1 + 0x24));
      FUN_10873fd8(param_1 + 0x7e,iVar1);
      FUN_1087405c(param_1[0x32],param_1 + 0x7e);
    }
  }
  else if (iVar1 == 2) {
    iVar1 = FUN_10874c04(param_1[0x32]);
    if (iVar1 == 0) {
      return 0;
    }
    FUN_10874010(param_1 + 0x7e,1,0x3b);
    FUN_10873fd8(param_1 + 0x7e,*(undefined1 *)(param_1 + 0x24));
    FUN_1087405c(param_1[0x32],param_1 + 0x7e);
  }
  else {
    if (iVar1 != 3) {
      return 1;
    }
    iVar1 = FUN_10874c04(param_1[0x32]);
    if (iVar1 == 0) {
      return 0;
    }
  }
  *param_2 = *param_2 + 1;
  return 0;
}

