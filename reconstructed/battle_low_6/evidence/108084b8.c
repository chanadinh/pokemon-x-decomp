/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_108084b8(int param_1,undefined4 param_2,uint *param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  uVar1 = *param_3;
  uVar3 = param_3[1];
  uVar2 = param_3[2];
  iVar4 = *(int *)(param_1 + 8);
  if (0x17 < (uVar1 & 0xff)) {
    FUN_10800394(0,0);
  }
  iVar4 = iVar4 + (uVar1 & 0xff) * 4;
  if (*(int *)(iVar4 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  FUN_1082ad20(*(undefined4 *)(iVar4 + 0x84),uVar3 & 0xff,uVar2 & 0xff);
  return 1;
}

