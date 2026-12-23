/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10809888(int param_1,undefined4 param_2,uint *param_3)

{
  uint uVar1;
  uint uVar2;
  undefined4 uVar3;
  
  uVar2 = param_3[1];
  uVar3 = *(undefined4 *)(param_1 + 0x40);
  uVar1 = *param_3 & 0xff;
  if (10 < uVar1) {
    FUN_10800394(0,0);
  }
  if (uVar1 == 10) {
    FUN_10800394(0,0);
  }
  FUN_108712c0(uVar3,uVar1,uVar2,0);
  return 1;
}

