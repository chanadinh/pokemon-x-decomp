/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10871850(int param_1)

{
  int iVar1;
  
  if (DAT_108fcb84 != 0x10a8) {
    DAT_108fcb84 = 0x10a8;
  }
  if (*(int *)(param_1 + 0x6b8) != 0xff) {
    iVar1 = *(int *)(param_1 + 400);
    if (*(char *)(iVar1 + 0x4d8) == '\0') {
      iVar1 = thunk_FUN_0012f7d0(*(undefined4 *)(iVar1 + 0x464),0);
    }
    else {
      iVar1 = thunk_FUN_0012f7d0(*(undefined4 *)(iVar1 + 0x464),1);
    }
    if (iVar1 == 0) {
      return 0;
    }
  }
  return 1;
}

