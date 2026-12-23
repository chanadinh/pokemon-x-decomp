/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080f804(int param_1,undefined4 param_2,uint *param_3,undefined4 param_4)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = *param_3;
  iVar2 = *(int *)(param_1 + 8);
  if (0x17 < (uVar1 & 0xff)) {
    FUN_10800394(0,0,0,param_4,param_4);
  }
  iVar2 = iVar2 + (uVar1 & 0xff) * 4;
  if (*(int *)(iVar2 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  iVar2 = *(int *)(iVar2 + 0x84);
  FUN_1082b064(iVar2,iVar2 + (param_3[1] & 0xff) * 0xe + 0x116,param_3[4] & 0xffff,param_3[2] & 0xff
               ,param_3[3] != 0);
  return 1;
}

