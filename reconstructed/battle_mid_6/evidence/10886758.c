/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10886758(undefined4 param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int local_24 [2];
  int local_1c;
  int local_18 [2];
  
  thunk_FUN_003acdc8(param_1,local_24,1);
  thunk_FUN_003acdc8(param_1,&local_1c,1);
  thunk_FUN_003acdc8(param_1,local_18,1);
  local_24[0] = param_2[local_24[0] + 0x1b4];
  if (local_1c == 8 && local_24[0] == 0) {
    iVar1 = (**(code **)(*param_2 + 0xf4))(param_2);
    if (iVar1 == 1) {
      local_1c = 9;
    }
    else if (iVar1 == 2) {
      local_1c = 10;
    }
  }
  iVar1 = local_1c;
  piVar3 = (int *)param_2[local_24[0] + 0x46];
  iVar2 = (**(code **)(*piVar3 + 0x98))(piVar3);
  if (iVar2 != 0) {
    thunk_FUN_00429b84(piVar3[0x2e],iVar1);
    thunk_FUN_00429e10(piVar3[0x2e],local_18[0] != 0);
  }
  return;
}

