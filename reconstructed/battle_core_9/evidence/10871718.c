/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10871718(int *param_1)

{
  ushort uVar1;
  ushort uVar2;
  uint uVar3;
  uint uVar4;
  ushort uVar5;
  uint unaff_r5;
  int iVar6;
  bool bVar7;
  
  if ((char)param_1[0x3a] == '\0') {
    uVar3 = param_1[0x35];
    *(undefined1 *)(param_1 + 0x3a) = 1;
    *(short *)((int)param_1 + 0xea) = (short)uVar3;
    uVar4 = 0;
    if ((uVar3 & 0xffff) != 0) {
      do {
        iVar6 = uVar4 * 2;
        uVar4 = uVar4 + 1;
        *(undefined2 *)((int)(param_1 + 0x35) + iVar6 + 0x18) = *(undefined2 *)(param_1[0x36] + 10);
      } while (uVar4 < *(ushort *)((int)param_1 + 0xea));
    }
  }
  uVar1 = *(ushort *)((int)param_1 + 0xea);
  uVar3 = 0;
  if (uVar1 == 0) {
    return;
  }
  do {
    uVar5 = (ushort)*(byte *)(param_1 + 0x3a);
    iVar6 = *param_1;
    bVar7 = uVar5 != 0;
    uVar4 = unaff_r5;
    if (bVar7) {
      uVar4 = (uint)*(ushort *)((int)param_1 + 0xea);
    }
    if (bVar7 && uVar3 < uVar4) {
      uVar5 = *(ushort *)((int)param_1 + uVar3 * 2 + 0xec);
    }
    unaff_r5 = iVar6 + 0xa00;
    uVar2 = *(ushort *)(iVar6 + 0xa4e);
    if (!bVar7 || uVar4 <= uVar3) {
      uVar5 = 0;
    }
    if (uVar2 < 3) {
      *(ushort *)(iVar6 + 0xa4e) = uVar2 + 1;
      *(ushort *)(iVar6 + (uint)uVar2 * 2 + 0xa48) = uVar5;
    }
    uVar3 = uVar3 + 1;
  } while (uVar3 < uVar1);
  return;
}

