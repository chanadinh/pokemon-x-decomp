/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10880820(undefined4 param_1,int param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_10;
  
  iVar1 = *(int *)(param_3 + 0xc);
  local_10 = param_4;
  thunk_FUN_003acdc8(param_1,&local_10,1);
  iVar1 = *(int *)(param_2 + iVar1 * 4 + 0x414);
  if (iVar1 != 0) {
    thunk_FUN_0014ddf4(*(undefined4 *)(iVar1 + 8),local_10);
  }
  return;
}

