/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080b244(undefined4 *param_1,undefined4 param_2,uint *param_3)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = param_1[2];
  uVar1 = *param_3 & 0xff;
  if (3 < uVar1) {
    FUN_10800394(0,0);
  }
  FUN_10870554(*param_1,iVar2 + uVar1 * 0x1c + 4,uVar1);
  return 1;
}

