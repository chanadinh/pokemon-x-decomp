/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_108837c0(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20 [2];
  int local_18 [2];
  
  iVar3 = *(int *)(param_3 + 0xc);
  thunk_FUN_003acda4(param_1,&local_28,1);
  thunk_FUN_003acdc8(param_1,local_18,1);
  thunk_FUN_003acdc8(param_1,&local_2c,1);
  thunk_FUN_003acdc8(param_1,&local_24,1);
  thunk_FUN_003acda4(param_1,local_20,1);
  param_2 = param_2 + iVar3 * 4;
  iVar3 = 0;
  iVar2 = *(int *)(param_2 + 0x45c);
  if (0 < iVar2) {
    do {
      iVar1 = *(int *)(*(int *)(param_2 + 0x448) + iVar3 * 4);
      if (iVar1 != 0) {
        *(undefined4 *)(iVar1 + 0x1d8) = local_28;
        *(bool *)(iVar1 + 0x1dc) = local_18[0] != 0;
        *(undefined4 *)(iVar1 + 0x1e0) = local_2c;
        *(undefined4 *)(iVar1 + 0x1e4) = local_24;
        *(undefined4 *)(iVar1 + 0x1e8) = local_20[0];
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < iVar2);
  }
  return;
}

