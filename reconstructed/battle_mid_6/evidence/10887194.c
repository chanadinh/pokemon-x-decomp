/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10887194(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 local_1c;
  int local_18;
  
  iVar2 = *(int *)(param_3 + 0xc);
  thunk_FUN_003acdc8(param_1,&local_1c,1);
  thunk_FUN_003acdc8(param_1,&local_18,1);
  iVar1 = FUN_10854a98(*(undefined4 *)(param_2 + 0x1a0),0x22,local_1c,0);
  if (iVar1 == 0) {
    thunk_FUN_0011e864(0,0);
  }
  param_2 = param_2 + iVar2 * 4;
  iVar2 = 0;
  iVar3 = *(int *)(param_2 + 0x324);
  if (0 < iVar3) {
    do {
      FUN_1085f5fc(*(undefined4 *)(*(int *)(param_2 + 0x34c) + iVar2 * 4),iVar1,3,1,local_18 != 0);
      iVar2 = iVar2 + 1;
    } while (iVar2 < iVar3);
  }
  return;
}

