/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

uint FUN_10870900(undefined4 param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  undefined4 uVar5;
  uint uVar6;
  bool bVar7;
  
  uVar1 = (param_2 & 0x7fff) >> 10;
  uVar2 = (param_2 & 0x3ff) >> 5;
  uVar4 = FUN_10860c80(param_1);
  uVar6 = uVar4;
  if (uVar2 != 0x12) {
    uVar6 = param_2 & 0x1f;
  }
  if (uVar2 != 0x12 && uVar2 != uVar6) {
    uVar5 = FUN_10860c80(param_1);
    uVar6 = FUN_10860b80(uVar4,uVar5);
    uVar4 = uVar6;
  }
  bVar7 = uVar1 != 0x12;
  if (bVar7) {
    uVar6 = param_2 & 0x1f;
  }
  uVar3 = uVar6;
  if (bVar7 && uVar1 != uVar6) {
    uVar3 = uVar2;
  }
  if ((bVar7 && uVar1 != uVar6) && uVar1 != uVar3) {
    uVar5 = FUN_10860c80(param_1);
    uVar4 = FUN_10860b80(uVar4,uVar5);
  }
  return uVar4;
}

