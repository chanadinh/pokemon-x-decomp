/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_108873c8(undefined4 param_1,int param_2,int param_3)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined1 auStack_34 [12];
  int local_28;
  
  uVar5 = *(uint *)(param_3 + 0xc);
  iVar8 = *(int *)(param_3 + 8) - *(int *)(param_3 + 4);
  thunk_FUN_003acec8(param_1,auStack_34,1);
  thunk_FUN_003acdc8(param_1,&local_28,1);
  iVar7 = param_2 + uVar5 * 4;
  iVar3 = 0;
  iVar6 = *(int *)(iVar7 + 0x2d4);
  if (0 < iVar6) {
    do {
      if (iVar3 < *(int *)(iVar7 + 0x2d4)) {
        piVar4 = *(int **)(*(int *)(iVar7 + 0x2fc) + iVar3 * 4);
      }
      else {
        piVar4 = (int *)0x0;
      }
      if ((uVar5 < 10) && (piVar4 != (int *)0x0)) {
        cVar1 = '\0';
        if (local_28 != 0) {
          cVar1 = *(char *)(param_2 + 0x25d);
        }
        if (local_28 != 0 && cVar1 != '\0') {
          (**(code **)(*piVar4 + 0x88))(piVar4,1);
        }
        if (iVar8 == 0) {
          (**(code **)(*piVar4 + 0xc))(piVar4,auStack_34);
        }
        else {
          uVar2 = (**(code **)(*piVar4 + 8))(piVar4);
          FUN_10857b60(*(undefined4 *)(param_2 + 0x194),piVar4,uVar2,auStack_34,iVar8);
        }
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < iVar6);
  }
  return;
}

