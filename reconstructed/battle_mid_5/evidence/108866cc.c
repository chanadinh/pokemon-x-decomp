/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_108866cc(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 local_24;
  undefined1 auStack_20 [12];
  
  iVar2 = *(int *)(param_3 + 4);
  iVar1 = *(int *)(param_3 + 8);
  iVar3 = *(int *)(param_3 + 0xc);
  thunk_FUN_003acdc8(param_1,&local_24,1);
  thunk_FUN_003acec8(param_1,auStack_20,1);
  FUN_1085419c(param_2,*(undefined4 *)(param_2 + iVar3 * 4 + 0x470),iVar1 - iVar2,local_24,
               auStack_20);
  return;
}

