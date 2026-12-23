/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10887a0c(undefined4 param_1,int param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int local_10;
  
  local_10 = param_4;
  thunk_FUN_003acdc8(param_1,&local_10,1);
  iVar2 = *(int *)(param_2 + local_10 * 4 + 0x6d0);
  iVar3 = *(int *)(param_2 + 400);
  if (iVar2 != 0 && iVar2 != 2) {
    *(undefined1 *)(iVar3 + 0x34b) = 1;
    uVar1 = DAT_108fcbfc;
    *(undefined4 *)(iVar3 + 0x364) = DAT_108fcbf8;
    *(undefined4 *)(iVar3 + 0x368) = uVar1;
    return;
  }
  *(undefined1 *)(iVar3 + 0x34a) = 1;
  uVar1 = DAT_108fcbe4;
  *(undefined4 *)(iVar3 + 0x35c) = DAT_108fcbe0;
  *(undefined4 *)(iVar3 + 0x360) = uVar1;
  return;
}

