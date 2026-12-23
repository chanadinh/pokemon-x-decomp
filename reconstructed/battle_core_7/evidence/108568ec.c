/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_108568ec(byte param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(DAT_108f8334 + 0xc);
  if (DAT_108f8328 == '\0') {
    if (iVar1 == 0) {
      return;
    }
    iVar1 = thunk_FUN_00497c60(iVar1,0);
    param_1 = *(byte *)(iVar1 + 0xb7) & 0xfe | param_1;
  }
  else {
    if (iVar1 == 0) {
      return;
    }
    iVar1 = thunk_FUN_00497c60(iVar1,0);
    param_1 = *(byte *)(iVar1 + 0xb7) & 0xfe;
  }
  *(byte *)(iVar1 + 0xb7) = param_1;
  return;
}

