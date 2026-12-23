/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10889668(int param_1,int param_2)

{
  int iVar1;
  int aiStack_48 [6];
  undefined4 auStack_30 [6];
  
  iVar1 = 0;
  do {
    thunk_FUN_003acdc8(param_1,aiStack_48 + iVar1,1);
    thunk_FUN_003acdc8(param_1,auStack_30 + iVar1,1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 6);
  if (aiStack_48[*(byte *)(param_2 + 0x73d)] != 0) {
    thunk_FUN_003ad068(param_1);
  }
  *(undefined4 *)(param_1 + 0x18) = auStack_30[*(byte *)(param_2 + 0x73d)];
  return;
}

