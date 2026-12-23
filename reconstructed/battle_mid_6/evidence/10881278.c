/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10881278(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int local_20;
  int local_1c [2];
  
  thunk_FUN_003acdc8(param_1,&local_20,1);
  thunk_FUN_003acdc8(param_1,local_1c,1);
  iVar4 = 1;
  if (local_20 == 1) {
    iVar4 = FUN_108567f8(param_2);
    iVar3 = 0;
    if (iVar4 < 1) {
      return;
    }
  }
  else {
    iVar3 = 0;
  }
  do {
    piVar1 = (int *)FUN_1086e340(param_2,local_20,iVar3);
    if ((piVar1 != (int *)0x0) && (iVar2 = (**(code **)(*piVar1 + 0x98))(piVar1), iVar2 != 0)) {
      (**(code **)(*piVar1 + 0xfc))(piVar1,local_1c[0] != 0,0);
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < iVar4);
  return;
}

