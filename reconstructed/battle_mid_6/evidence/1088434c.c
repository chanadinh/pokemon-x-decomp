/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_1088434c(undefined4 param_1,int param_2)

{
  char cVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int local_20;
  undefined4 local_1c [2];
  
  thunk_FUN_003acdc8(param_1,&local_20,1);
  thunk_FUN_003acdc8(param_1,local_1c,1);
  iVar5 = 1;
  if (local_20 == 1) {
    iVar5 = FUN_108567f8(param_2);
    iVar4 = 0;
    if (iVar5 < 1) {
      return;
    }
  }
  else {
    iVar4 = 0;
  }
  do {
    piVar2 = (int *)FUN_1086e340(param_2,local_20,iVar4);
    if (piVar2 != (int *)0x0) {
      iVar3 = (**(code **)(*piVar2 + 0x98))(piVar2);
      cVar1 = '\0';
      if (iVar3 != 0) {
        cVar1 = *(char *)(param_2 + 0xed);
      }
      if (iVar3 != 0 && cVar1 != '\0') {
        thunk_FUN_00374d50(*(undefined4 *)(param_2 + 0x1ec),piVar2[0x29]);
      }
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 < iVar5);
  return;
}

