/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

uint FUN_10873164(int param_1,int param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  uVar1 = 0;
  do {
    if ((byte)(&DAT_108d10db)[uVar1] <= param_3 &&
        param_3 <= ((byte)(&DAT_108d10db)[uVar1] + 5 & 0xff)) goto LAB_108731b8;
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 4);
  FUN_10800394(0,0);
  uVar1 = 0;
LAB_108731b8:
  param_2 = param_2 + uVar1 * 0x1c;
  uVar3 = (uint)*(byte *)(param_2 + 0x1c);
  uVar2 = 0;
  if (uVar3 == 0) {
    return 10;
  }
  while( true ) {
    if ((uVar2 & 0xff) < uVar3) {
      iVar4 = *(int *)(param_2 + 4 + (uVar2 & 0xff) * 4);
    }
    else {
      iVar4 = 0;
    }
    if (*(byte *)(iVar4 + 0x19) == param_3) break;
    uVar2 = uVar2 + 1;
    if (uVar3 <= uVar2) {
      return 10;
    }
  }
  if ((int)uVar2 < 0) {
    return 10;
  }
  uVar2 = uVar2 & 0xff;
  uVar3 = 0;
  do {
    if (*(byte *)(param_1 + uVar3 + 0x7ec) == uVar1) {
      if (uVar2 == 0) {
        if (uVar3 == 10) {
          return 10;
        }
        return uVar3;
      }
      uVar2 = uVar2 - 1 & 0xff;
    }
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 10);
  return 10;
}

