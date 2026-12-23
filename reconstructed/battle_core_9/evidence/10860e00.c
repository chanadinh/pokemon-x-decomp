/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

uint FUN_10860e00(undefined4 param_1)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  switch(param_1) {
  default:
    FUN_10800394(0,0);
    break;
  case 1:
  case 3:
  case 4:
  case 5:
    uVar2 = 1;
    break;
  case 2:
    iVar1 = thunk_FUN_00174bb4(DAT_108fca54,3);
    uVar2 = (iVar1 + 2) * 8 & 0x1f8U | 2;
  }
  return uVar2;
}

