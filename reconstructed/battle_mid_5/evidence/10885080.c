/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10885080(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 local_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 local_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  
  iVar3 = *(int *)(param_3 + 0xc);
  thunk_FUN_003acec8(param_1,&local_28,1);
  thunk_FUN_003acec8(param_1,&local_1c,1);
  param_2 = param_2 + iVar3 * 4;
  iVar3 = 0;
  iVar1 = *(int *)(param_2 + 0x45c);
  if (0 < iVar1) {
    do {
      iVar2 = *(int *)(*(int *)(param_2 + 0x448) + iVar3 * 4);
      if (iVar2 != 0) {
        *(undefined4 *)(iVar2 + 0x104) = local_28;
        *(undefined4 *)(iVar2 + 0x108) = uStack_24;
        *(undefined4 *)(iVar2 + 0x10c) = uStack_20;
        *(undefined4 *)(iVar2 + 0x110) = local_1c;
        *(undefined4 *)(iVar2 + 0x114) = uStack_18;
        *(undefined4 *)(iVar2 + 0x118) = uStack_14;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < iVar1);
  }
  return;
}

