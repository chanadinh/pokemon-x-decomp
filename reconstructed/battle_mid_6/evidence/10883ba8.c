/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10883ba8(undefined4 param_1,int param_2,int param_3)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined1 auStack_34 [12];
  int local_28 [2];
  
  iVar3 = *(int *)(param_3 + 0xc);
  iVar7 = *(int *)(param_3 + 8) - *(int *)(param_3 + 4);
  thunk_FUN_003acec8(param_1,auStack_34,1);
  thunk_FUN_003acdc8(param_1,local_28,1);
  iVar6 = param_2 + iVar3 * 4;
  iVar3 = 0;
  iVar5 = *(int *)(iVar6 + 0x324);
  if (0 < iVar5) {
    do {
      piVar4 = *(int **)(*(int *)(iVar6 + 0x34c) + iVar3 * 4);
      cVar1 = '\0';
      if (local_28[0] != 0) {
        cVar1 = *(char *)(param_2 + 0x25d);
      }
      if (local_28[0] != 0 && cVar1 != '\0') {
        (**(code **)(*piVar4 + 0x88))(piVar4,1);
      }
      if (piVar4 != (int *)0x0) {
        if (iVar7 == 0) {
          (**(code **)(*piVar4 + 0xc))(piVar4,auStack_34);
        }
        else {
          uVar2 = (**(code **)(*piVar4 + 8))(piVar4);
          FUN_10857b60(*(undefined4 *)(param_2 + 0x194),piVar4,uVar2,auStack_34,iVar7);
        }
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < iVar5);
  }
  return;
}

