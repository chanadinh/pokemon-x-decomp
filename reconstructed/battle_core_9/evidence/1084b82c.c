/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

int FUN_1084b82c(int param_1,undefined4 param_2)

{
  char *pcVar1;
  int iVar2;
  
  iVar2 = 0;
  switch(param_2) {
  default:
    FUN_10800394(0,0);
    goto LAB_1084b8b0;
  case 1:
    pcVar1 = (char *)(param_1 + 0x104);
    break;
  case 2:
    pcVar1 = (char *)(param_1 + 0x105);
    break;
  case 3:
    pcVar1 = (char *)(param_1 + 0x106);
    break;
  case 4:
    pcVar1 = (char *)(param_1 + 0x107);
    break;
  case 5:
    pcVar1 = (char *)(param_1 + 0x108);
    break;
  case 6:
    pcVar1 = (char *)(param_1 + 0x109);
    break;
  case 7:
    pcVar1 = (char *)(param_1 + 0x10a);
  }
  iVar2 = (int)*pcVar1;
LAB_1084b8b0:
  return 0xc - iVar2;
}

