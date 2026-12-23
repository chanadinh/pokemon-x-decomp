/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10880748(undefined4 param_1,int param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined4 uStack_28;
  
  iVar5 = *(int *)(param_3 + 8) - *(int *)(param_3 + 4);
  uStack_28 = param_4;
  thunk_FUN_003acdc8(param_1,&uStack_28,1);
  if (iVar5 == 0) {
    iVar5 = 0x28;
  }
  uVar3 = 0;
  do {
    iVar4 = *(int *)(*(int *)(param_2 + 400) + (uVar3 & 0xff) * 4 + 0x798);
    if (iVar4 != 0) {
      iVar1 = FUN_10874420(*(undefined4 *)(iVar4 + 0xc),0xd);
      FUN_10874420(*(undefined4 *)(iVar4 + 0xc),0xe);
      iVar2 = (**(code **)(**(int **)(iVar4 + 4) + 0xbc))();
      if ((iVar2 == 0) && (*(int *)(iVar4 + 0x40) != iVar1)) {
        iVar2 = FUN_1085f844(*(undefined4 *)(iVar4 + 0xc));
        if ((iVar2 == 0) || (*(int *)(iVar4 + 0x3c) != 0)) {
          *(undefined1 *)(iVar4 + 0x35) = 0;
        }
        *(undefined1 *)(iVar4 + 0x50) = 1;
        *(int *)(iVar4 + 0x40) = iVar1;
        *(int *)(iVar4 + 0x48) = iVar5;
        *(undefined4 *)(iVar4 + 0x4c) = 5;
      }
    }
    uVar3 = uVar3 + 1;
  } while ((int)uVar3 < 6);
  return;
}

