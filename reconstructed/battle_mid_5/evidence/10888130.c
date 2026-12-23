/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10888130(undefined4 param_1,int param_2,int param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int local_18;
  
  iVar2 = *(int *)(param_3 + 0xc);
  local_18 = param_4;
  thunk_FUN_003acdc8(param_1,&local_18,1);
  param_2 = param_2 + iVar2 * 4;
  iVar2 = 0;
  iVar3 = *(int *)(param_2 + 0x2d4);
  if (0 < iVar3) {
    do {
      if ((iVar2 < *(int *)(param_2 + 0x2d4)) &&
         (piVar1 = *(int **)(*(int *)(param_2 + 0x2fc) + iVar2 * 4), piVar1 != (int *)0x0)) {
        (**(code **)(*piVar1 + 0xa8))(piVar1,local_18 != 0);
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < iVar3);
  }
  return;
}

