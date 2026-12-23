/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10860270(int param_1,int param_2)

{
  undefined4 uVar1;
  
  uVar1 = *(undefined4 *)(param_2 + 0x80);
  if (*(int *)(param_1 + 8) != 0) {
    thunk_FUN_00139b38(uVar1);
    *(undefined4 *)(param_1 + 8) = 0;
  }
  if (*(int *)(param_1 + 4) != 0xffff) {
    thunk_FUN_003596e8(uVar1);
    *(undefined4 *)(param_1 + 4) = 0xffff;
  }
  *(undefined4 *)(param_1 + 0x14) = 0;
  *(undefined4 *)(param_1 + 0x18) = 0;
  *(undefined4 *)(param_1 + 0x1c) = 0;
  *(undefined4 *)(param_1 + 0x20) = 0;
  if (*(int *)(param_1 + 0xc) != 0) {
    thunk_FUN_003593bc();
    thunk_FUN_002ff520();
    *(undefined4 *)(param_1 + 0xc) = 0;
  }
  if (*(int *)(param_1 + 0x10) != 0) {
    thunk_FUN_003593bc();
    thunk_FUN_002ff520();
    *(undefined4 *)(param_1 + 0x10) = 0;
  }
  return;
}

