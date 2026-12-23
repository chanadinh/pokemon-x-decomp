/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_1088133c(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int local_30;
  int local_2c;
  undefined1 auStack_28 [20];
  
  iVar4 = *(int *)(param_3 + 0xc);
  iVar1 = *(int *)(param_3 + 4);
  iVar3 = *(int *)(param_3 + 8);
  thunk_FUN_003acdc8(param_1,&local_2c,1);
  thunk_FUN_003acdc8(param_1,&local_30,1);
  thunk_FUN_003acec8(param_1,auStack_28,1);
  piVar5 = *(int **)(param_2 + iVar4 * 4 + 0x470);
  if (local_2c == 0) {
    param_2 = param_2 + local_30 * 4;
    if (*(int *)(param_2 + 0x2d4) < 1) {
      return;
    }
    piVar2 = *(int **)(param_2 + 0x2fc);
  }
  else {
    if (local_2c != 1) {
      return;
    }
    piVar2 = *(int **)(param_2 + local_30 * 4 + 0x34c);
  }
  iVar4 = *piVar2;
  if (iVar4 != 0) {
    (**(code **)(*piVar5 + 0x18))(piVar5,auStack_28);
    piVar5[0x1f] = iVar4;
    piVar5[0x20] = 0;
    piVar5[0x21] = iVar3 - iVar1;
    *(undefined1 *)(piVar5 + 0x22) = 1;
  }
  return;
}

