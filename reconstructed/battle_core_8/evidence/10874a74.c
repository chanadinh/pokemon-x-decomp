/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10874a74(int param_1)

{
  int iVar1;
  
  if (DAT_108fcb84 != 0xb66) {
    DAT_108fcb84 = 0xb66;
  }
  iVar1 = *(int *)(param_1 + 0x6b8);
  if (iVar1 == 0) {
    if (*(char *)(param_1 + 0x73f) == '\0') {
      if (*(char *)(param_1 + 0x740) == '\0') {
        FUN_10859464(param_1,0x282);
      }
      else {
        FUN_10859464(param_1,0x283);
      }
      iVar1 = 10;
    }
    else {
      FUN_1083af4c(param_1);
      iVar1 = *(int *)(param_1 + 0x6b8) + 1;
    }
    *(int *)(param_1 + 0x6b8) = iVar1;
  }
  else {
    if (iVar1 == 1) {
      iVar1 = FUN_1083b6a8(param_1);
    }
    else {
      if (iVar1 != 10) {
        if (iVar1 == 100) {
          return 1;
        }
        return 0;
      }
      iVar1 = FUN_10858cb8(param_1,0);
    }
    if (iVar1 != 0) {
      FUN_10859cc4(*(int *)(param_1 + 400) + 0x280);
      return 1;
    }
  }
  return 0;
}

