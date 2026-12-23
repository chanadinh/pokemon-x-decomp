/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

uint FUN_10873158(int param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  
  iVar1 = *(int *)(param_1 + 4);
  iVar3 = *(int *)(param_1 + 8);
  uVar2 = 0;
  do {
    if ((byte)(&DAT_108d10db)[uVar2] <= param_2 &&
        param_2 <= ((byte)(&DAT_108d10db)[uVar2] + 5 & 0xff)) goto LAB_108731b8;
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 4);
  FUN_10800394(0,0);
  uVar2 = 0;
LAB_108731b8:
  iVar3 = iVar3 + uVar2 * 0x1c;
  uVar5 = (uint)*(byte *)(iVar3 + 0x1c);
  uVar4 = 0;
  if (uVar5 == 0) {
    return 10;
  }
  while( true ) {
    if ((uVar4 & 0xff) < uVar5) {
      iVar6 = *(int *)(iVar3 + 4 + (uVar4 & 0xff) * 4);
    }
    else {
      iVar6 = 0;
    }
    if (*(byte *)(iVar6 + 0x19) == param_2) break;
    uVar4 = uVar4 + 1;
    if (uVar5 <= uVar4) {
      return 10;
    }
  }
  if ((int)uVar4 < 0) {
    return 10;
  }
  uVar4 = uVar4 & 0xff;
  uVar5 = 0;
  do {
    if (*(byte *)(iVar1 + uVar5 + 0x7ec) == uVar2) {
      if (uVar4 == 0) {
        if (uVar5 == 10) {
          return 10;
        }
        return uVar5;
      }
      uVar4 = uVar4 - 1 & 0xff;
    }
    uVar5 = uVar5 + 1 & 0xff;
  } while (uVar5 < 10);
  return 10;
}

