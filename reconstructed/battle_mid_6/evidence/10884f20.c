/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10884f20(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 local_20;
  int local_1c;
  
  iVar2 = *(int *)(param_3 + 0xc);
  thunk_FUN_003acdc8(param_1,&local_20,1);
  thunk_FUN_003acdc8(param_1,&local_1c,1);
  iVar4 = param_2 + iVar2 * 4;
  iVar2 = 0;
  iVar3 = *(int *)(iVar4 + 0x45c);
  if (0 < iVar3) {
    do {
      iVar5 = *(int *)(*(int *)(iVar4 + 0x448) + iVar2 * 4);
      if (iVar5 != 0) {
        iVar1 = FUN_10854a98(*(undefined4 *)(param_2 + 0x1a0),0x22,local_20,0);
        if (iVar1 == 0) {
          thunk_FUN_0011e864(0,0);
        }
        else {
          *(int *)(iVar5 + 0x70) = iVar1;
          *(bool *)(iVar5 + 0x6c) = local_1c != 0;
        }
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < iVar3);
  }
  return;
}

