/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10882108(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 local_18;
  int local_14 [2];
  
  thunk_FUN_003acdc8(param_1,&local_18,1);
  thunk_FUN_003acdc8(param_1,local_14,1);
  piVar1 = (int *)FUN_1086e340(param_2,local_18,0);
  if ((piVar1 != (int *)0x0) && (iVar2 = (**(code **)(*piVar1 + 0x98))(piVar1), iVar2 != 0)) {
    (**(code **)(*piVar1 + 0x100))(piVar1,local_14[0] != 0);
  }
  return;
}

