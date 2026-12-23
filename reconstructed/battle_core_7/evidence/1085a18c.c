/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_1085a18c(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar1 = thunk_FUN_0016b198(*(undefined4 *)(param_1 + 0x65c),iVar2);
    if (iVar1 != 0) {
      thunk_FUN_0014ddf4(*(undefined4 *)(param_1 + 0x65c),iVar2);
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 2);
  thunk_FUN_0011d40c(*(undefined4 *)(param_1 + 0x65c),param_2,1);
  thunk_FUN_0011d3e0(*(undefined4 *)(param_1 + 0x65c),param_2,1);
  thunk_FUN_00111a08(*(undefined4 *)(param_1 + 0x65c),param_2);
  return;
}

