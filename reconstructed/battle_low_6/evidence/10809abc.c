/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10809abc(int param_1,undefined4 param_2,uint *param_3)

{
  undefined2 uVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = *param_3;
  iVar3 = *(int *)(param_1 + 8);
  if (0x17 < (uVar2 & 0xff)) {
    FUN_10800394(0,0);
  }
  iVar3 = iVar3 + (uVar2 & 0xff) * 4;
  if (*(int *)(iVar3 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  uVar1 = (undefined2)param_3[1];
  if ((param_3[1] & 0xffff) == 0) {
    uVar1 = 1;
  }
  *(undefined2 *)(*(int *)(iVar3 + 0x84) + 0x150) = uVar1;
  return 1;
}

