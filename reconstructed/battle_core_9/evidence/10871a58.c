/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10871a58(int *param_1,undefined4 param_2,undefined1 param_3,undefined1 param_4)

{
  int iVar1;
  
  if (DAT_108fcb84 != 0x12b4) {
    DAT_108fcb84 = 0x12b4;
  }
  FUN_1086fd18((undefined1 *)((int)param_1 + 0x6ca),0xff);
  *(undefined1 *)((int)param_1 + 0x25d) = 0;
  *(undefined1 *)(param_1 + 0x1b2) = param_3;
  *(undefined1 *)((int)param_1 + 0x6c9) = param_4;
  *(undefined1 *)((int)param_1 + 0x6ca) = param_4;
  param_1[0x1ae] = 0;
  param_1[0x1af] = 0;
  iVar1 = (**(code **)(*param_1 + 0xbc))(param_1);
  if (iVar1 == 0) {
    iVar1 = (**(code **)(*param_1 + 0xc0))(param_1);
    if (iVar1 == 0) {
      thunk_FUN_00425b1c(0xd002b,0,0xffffffff,0);
      return;
    }
  }
  return;
}

