/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_108673f8(uint param_1,undefined *param_2)

{
  byte *pbVar1;
  uint uVar2;
  ushort *puVar3;
  uint uVar4;
  undefined *puVar5;
  uint uVar6;
  
  if (5 < param_1) {
    FUN_10800394(0,0);
  }
  puVar3 = (ushort *)(&DAT_108d1d14 + param_1 * 0xe);
  uVar6 = (uint)*puVar3;
  if (uVar6 != 0) {
    uVar2 = uVar6 & 1;
    uVar4 = 0;
    if ((*puVar3 & 1) != 0) {
      do {
        if ((undefined *)(uint)*(byte *)((int)puVar3 + uVar4 + 4) == param_2) {
          return 1;
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 < uVar2);
    }
    for (; uVar2 < uVar6; uVar2 = uVar2 + 2) {
      puVar5 = (undefined *)((int)puVar3 + uVar2);
      pbVar1 = puVar5 + 4;
      if ((undefined *)(uint)*pbVar1 != param_2) {
        puVar5 = (undefined *)(uint)(byte)puVar5[5];
      }
      if ((undefined *)(uint)*pbVar1 == param_2 || puVar5 == param_2) {
        return 1;
      }
    }
  }
  uVar6 = (uint)*(ushort *)(&DAT_108d1d16 + param_1 * 0xe);
  if (uVar6 != 0) {
    uVar2 = uVar6 & 1;
    uVar4 = 0;
    if ((*(ushort *)(&DAT_108d1d16 + param_1 * 0xe) & 1) != 0) {
      do {
        if ((undefined *)(uint)*(byte *)((int)puVar3 + uVar4 + 9) == param_2) {
          return 1;
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 < uVar2);
    }
    for (; uVar2 < uVar6; uVar2 = uVar2 + 2) {
      puVar5 = (undefined *)((int)puVar3 + uVar2);
      pbVar1 = puVar5 + 9;
      if ((undefined *)(uint)*pbVar1 != param_2) {
        puVar5 = (undefined *)(uint)(byte)puVar5[10];
      }
      if ((undefined *)(uint)*pbVar1 == param_2 || puVar5 == param_2) {
        return 1;
      }
    }
  }
  return 0;
}

