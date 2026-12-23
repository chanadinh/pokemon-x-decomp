/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10808b0c(int param_1,undefined4 param_2,uint *param_3)

{
  byte bVar1;
  byte *pbVar2;
  uint uVar3;
  int iVar4;
  
  uVar3 = *param_3;
  iVar4 = *(int *)(param_1 + 8);
  if (0x17 < (uVar3 & 0xff)) {
    FUN_10800394(0,0);
  }
  iVar4 = iVar4 + (uVar3 & 0xff) * 4;
  if (*(int *)(iVar4 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  iVar4 = *(int *)(iVar4 + 0x84);
  uVar3 = param_3[2] & 0xff;
  switch(param_3[1] & 0xff) {
  default:
    FUN_10800394(0,0);
    return 1;
  case 1:
    pbVar2 = (byte *)(iVar4 + 0x104);
    break;
  case 2:
    pbVar2 = (byte *)(iVar4 + 0x105);
    break;
  case 3:
    pbVar2 = (byte *)(iVar4 + 0x106);
    break;
  case 4:
    pbVar2 = (byte *)(iVar4 + 0x107);
    break;
  case 5:
    pbVar2 = (byte *)(iVar4 + 0x108);
    break;
  case 6:
    pbVar2 = (byte *)(iVar4 + 0x109);
    break;
  case 7:
    pbVar2 = (byte *)(iVar4 + 0x10a);
  }
  bVar1 = *pbVar2;
  if (0 < (char)bVar1) {
    if ((int)((int)(char)bVar1 - uVar3) < 0) {
      uVar3 = (uint)bVar1;
    }
    *pbVar2 = bVar1 - (char)uVar3;
  }
  return 1;
}

