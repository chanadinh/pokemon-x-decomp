/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10882cb4(undefined4 param_1,int param_2)

{
  undefined1 auStack_20 [8];
  float local_18;
  int local_14 [2];
  
  thunk_FUN_003acec8(param_1,auStack_20,1);
  thunk_FUN_003acdc8(param_1,local_14,1);
  if ((local_14[0] == 1) && (*(char *)(param_2 + 0x25d) != '\0')) {
    local_18 = -local_18;
  }
  thunk_FUN_00139f88(*(undefined4 *)(param_2 + 200),auStack_20);
  return;
}

