/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

uint FUN_108c825c(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  undefined4 unaff_r4;
  undefined4 in_lr;
  
  uVar1 = (**(code **)(*param_1 + 0x5c))(param_1);
  iVar3 = param_1[3];
  uVar2 = FUN_1086f7c8(iVar3,uVar1,iVar3,param_4,unaff_r4,in_lr);
  if (*(char *)(*(int *)(iVar3 + 0x10) + 1) == '\x03') {
    uVar2 = uVar2 + 2 & 0xff;
  }
  return uVar2;
}

