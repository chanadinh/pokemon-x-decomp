/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10885e74(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 local_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  
  iVar3 = *(int *)(param_3 + 4);
  iVar1 = *(int *)(param_3 + 8);
  iVar4 = *(int *)(param_3 + 0xc);
  thunk_FUN_003acdc8(param_1,&local_3c,1);
  thunk_FUN_003acec8(param_1,&local_38,1);
  iVar6 = param_2 + iVar4 * 4;
  iVar4 = 0;
  iVar5 = *(int *)(iVar6 + 0x324);
  if (0 < iVar5) {
    do {
      iVar2 = *(int *)(*(int *)(iVar6 + 0x34c) + iVar4 * 4);
      local_2c = local_38;
      uStack_28 = uStack_34;
      uStack_24 = uStack_30;
      if (iVar2 != 0) {
        FUN_1085419c(param_2,iVar2,iVar1 - iVar3,local_3c,&local_2c);
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < iVar5);
  }
  return;
}

