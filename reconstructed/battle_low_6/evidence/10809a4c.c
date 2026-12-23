/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10809a4c(int param_1,undefined4 param_2,uint *param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  uVar1 = param_3[1];
  iVar3 = *(int *)(param_1 + 8);
  uVar2 = *param_3;
  if (0x17 < (uVar2 & 0xff)) {
    FUN_10800394(0,0);
  }
  iVar3 = iVar3 + (uVar2 & 0xff) * 4;
  if (*(int *)(iVar3 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  FUN_10871250(*(undefined4 *)(iVar3 + 0x84),uVar1 & 0xff,param_3[2] & 0xffff);
  return 1;
}

