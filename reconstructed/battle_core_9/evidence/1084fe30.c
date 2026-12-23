/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_1084fe30(int param_1)

{
  int iVar1;
  
  iVar1 = 0;
  switch(*(undefined1 *)(param_1 + 0xe1)) {
  case 1:
    iVar1 = 1;
    break;
  case 2:
    iVar1 = 2;
    break;
  case 3:
    iVar1 = 3;
    break;
  case 4:
    iVar1 = 8;
    break;
  case 5:
    iVar1 = 6;
    break;
  case 6:
    iVar1 = 7;
    break;
  case 8:
    iVar1 = 4;
    break;
  case 9:
    iVar1 = 5;
  }
  thunk_FUN_00335dc0(*(undefined4 *)(param_1 + 0x100),iVar1);
  thunk_FUN_0015e8d4(*(undefined4 *)(param_1 + 0x100));
  FUN_108568ec(1);
  FUN_10853d20(*(undefined4 *)(param_1 + 0xf4),(&DAT_108cf910)[iVar1 * 6]);
  return;
}

