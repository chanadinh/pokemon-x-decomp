/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10808c24(int param_1,undefined4 param_2,uint *param_3)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = *param_3;
  iVar2 = *(int *)(param_1 + 8);
  if (0x17 < (uVar1 & 0xff)) {
    FUN_10800394(0,0);
  }
  iVar2 = iVar2 + (uVar1 & 0xff) * 4;
  if (*(int *)(iVar2 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  iVar2 = *(int *)(iVar2 + 0x84);
  FUN_108714fc(iVar2,1,param_3[1] & 0xff);
  FUN_108714fc(iVar2,2,param_3[2] & 0xff);
  FUN_108714fc(iVar2,3,param_3[3] & 0xff);
  FUN_108714fc(iVar2,4,param_3[4] & 0xff);
  FUN_108714fc(iVar2,5,param_3[5] & 0xff);
  FUN_108714fc(iVar2,6,param_3[6] & 0xff);
  FUN_108714fc(iVar2,7,param_3[7] & 0xff);
  if ((param_3[8] & 0xff) < 4) {
    *(char *)(iVar2 + 0x155) = (char)param_3[8];
  }
  return 1;
}

