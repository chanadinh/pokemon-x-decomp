/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10871e3c(int param_1)

{
  int iVar1;
  
  if (DAT_108fcb84 != 0x1085) {
    DAT_108fcb84 = 0x1085;
  }
  if (*(int *)(param_1 + 0x6b8) != 0xff) {
    iVar1 = thunk_FUN_00423784(0xd025c,0xffffffff);
    if (iVar1 == 0) {
      return 0;
    }
    iVar1 = *(int *)(param_1 + 400);
    if (*(char *)(iVar1 + 0x4d8) == '\0') {
      iVar1 = thunk_FUN_0012f7d0(*(undefined4 *)(iVar1 + 0x464),2);
    }
    else {
      iVar1 = thunk_FUN_0012f7d0(*(undefined4 *)(iVar1 + 0x464),3);
    }
    if (iVar1 == 0) {
      return 0;
    }
  }
  return 1;
}

