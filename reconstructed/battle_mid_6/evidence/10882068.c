/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10882068(undefined4 param_1,int param_2,int param_3)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  undefined4 local_34 [2];
  undefined1 auStack_2c [16];
  int local_1c [2];
  
  iVar3 = *(int *)(param_3 + 4);
  iVar2 = *(int *)(param_3 + 8);
  iVar4 = *(int *)(param_3 + 0xc);
  thunk_FUN_003acdc8(param_1,local_34,1);
  thunk_FUN_003acdc8(param_1,local_1c,1);
  thunk_FUN_003acec8(param_1,auStack_2c,1);
  piVar5 = *(int **)(param_2 + iVar4 * 4 + 0x470);
  uVar1 = FUN_10855c34(param_2,local_34[0],0);
  (**(code **)(*piVar5 + 0x18))(piVar5,auStack_2c);
  *(undefined1 *)(piVar5 + 0x1e) = uVar1;
  piVar5[0x20] = local_1c[0];
  piVar5[0x21] = iVar2 - iVar3;
  *(undefined1 *)(piVar5 + 0x22) = 1;
  return;
}

