/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10807930(int param_1,undefined4 param_2,uint *param_3)

{
  char *pcVar1;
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
  iVar3 = *(int *)(iVar3 + 0x84);
  uVar2 = param_3[2] & 0xff;
  switch(param_3[1] & 0xff) {
  default:
    FUN_10800394(0,0);
    return 1;
  case 1:
    pcVar1 = (char *)(iVar3 + 0x104);
    break;
  case 2:
    pcVar1 = (char *)(iVar3 + 0x105);
    break;
  case 3:
    pcVar1 = (char *)(iVar3 + 0x106);
    break;
  case 4:
    pcVar1 = (char *)(iVar3 + 0x107);
    break;
  case 5:
    pcVar1 = (char *)(iVar3 + 0x108);
    break;
  case 6:
    pcVar1 = (char *)(iVar3 + 0x109);
    break;
  case 7:
    pcVar1 = (char *)(iVar3 + 0x10a);
  }
  iVar3 = (int)*pcVar1;
  if (iVar3 < 0xc) {
    if (0xc < (int)(iVar3 + uVar2)) {
      uVar2 = 0xc - iVar3;
    }
    *pcVar1 = (char)uVar2 + *pcVar1;
  }
  return 1;
}

