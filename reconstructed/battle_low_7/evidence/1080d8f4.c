/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080d8f4(int param_1,undefined4 param_2,uint *param_3)

{
  uint uVar1;
  int iVar2;
  undefined2 local_18;
  undefined2 local_16;
  undefined1 local_14;
  undefined1 local_13;
  undefined1 local_12;
  
  uVar1 = *param_3;
  iVar2 = *(int *)(param_1 + 8);
  if (0x17 < (uVar1 & 0xff)) {
    FUN_10800394(0,0);
  }
  iVar2 = iVar2 + (uVar1 & 0xff) * 4;
  if (*(int *)(iVar2 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  local_18 = (undefined2)param_3[4];
  local_14 = (undefined1)param_3[3];
  local_13 = (undefined1)param_3[1];
  local_16 = (undefined2)param_3[5];
  local_12 = (undefined1)param_3[2];
  FUN_1086fbcc(*(undefined4 *)(iVar2 + 0x84),&local_18);
  return 1;
}

