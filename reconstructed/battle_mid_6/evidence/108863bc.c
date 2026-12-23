/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_108863bc(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 local_18;
  uint local_14;
  int local_10;
  
  thunk_FUN_003acdc8(param_1,&local_18,1);
  thunk_FUN_003acdc8(param_1,&local_14,1);
  thunk_FUN_003acdc8(param_1,&local_10,1);
  piVar1 = (int *)FUN_1086e340(param_2,local_18,0);
  if ((piVar1 != (int *)0x0) && (iVar2 = (**(code **)(*piVar1 + 0x98))(piVar1), iVar2 != 0)) {
    (**(code **)(*piVar1 + 0xd0))(piVar1,local_14 & 0xff);
    (**(code **)(*piVar1 + 0xcc))(piVar1,0);
    if (local_10 == 1) {
      piVar1[0x1d] = 0x13;
    }
  }
  return;
}

