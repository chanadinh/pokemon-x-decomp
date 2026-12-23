/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10885f14(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 local_1c;
  int local_18;
  
  iVar3 = *(int *)(param_3 + 0xc);
  thunk_FUN_003acdc8(param_1,&local_1c,1);
  thunk_FUN_003acdc8(param_1,&local_18,1);
  iVar1 = FUN_10854a98(*(undefined4 *)(param_2 + 0x1a0),0x22,local_1c,0);
  if (iVar1 == 0) {
    thunk_FUN_0011e864(0,0);
  }
  param_2 = param_2 + iVar3 * 4;
  iVar3 = 0;
  iVar4 = *(int *)(param_2 + 0x324);
  if (0 < iVar4) {
    do {
      iVar2 = *(int *)(*(int *)(param_2 + 0x34c) + iVar3 * 4);
      if (*(int *)(iVar2 + 0xb0) != 0) {
        FUN_1085f5fc(iVar2,iVar1,2,2,local_18 != 0);
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < iVar4);
  }
  return;
}

