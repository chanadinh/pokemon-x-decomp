/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

int FUN_1086a7fc(int param_1,undefined4 *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  
  for (iVar1 = param_3;
      (iVar5 = -1, iVar1 < (int)(uint)*(byte *)(param_1 + 0x108c) &&
      (iVar5 = iVar1, (undefined4 *)(param_1 + iVar1 * 0x10 + 0x10bc) != param_2));
      iVar1 = iVar1 + 1) {
  }
  while ((iVar1 = -1, param_3 < (int)(uint)*(byte *)(param_1 + 0x108c) &&
         (iVar1 = param_3, *(char *)(param_1 + param_3 * 0x10 + 0x10c9) != '\0'))) {
    param_3 = param_3 + 1;
  }
  bVar7 = iVar5 < 0;
  iVar4 = iVar5;
  if (!bVar7) {
    iVar4 = iVar1;
  }
  bVar6 = iVar4 == 0;
  bVar8 = iVar1 < 0;
  if (!bVar7 && !bVar8) {
    bVar6 = iVar5 == iVar1;
  }
  if (bVar6 || ((bVar7 || bVar8) || iVar5 < iVar1)) {
    param_3 = -1;
  }
  if (!bVar6 && ((!bVar7 && !bVar8) && iVar1 <= iVar5)) {
    uVar9 = param_2[1];
    uVar10 = param_2[2];
    uVar11 = param_2[3];
    iVar4 = iVar5 - iVar1;
    *(undefined4 *)(param_1 + 0x11fc) = *param_2;
    *(undefined4 *)(param_1 + 0x1200) = uVar9;
    *(undefined4 *)(param_1 + 0x1204) = uVar10;
    *(undefined4 *)(param_1 + 0x1208) = uVar11;
    if (0 < iVar4) {
      iVar2 = 0;
      do {
        iVar4 = iVar4 + -1;
        iVar3 = param_1 + (iVar5 + iVar2) * 0x10;
        iVar2 = iVar2 + -1;
        *(undefined4 *)(iVar3 + 0x10bc) = *(undefined4 *)(iVar3 + 0x10ac);
        *(undefined4 *)(iVar3 + 0x10c0) = *(undefined4 *)(iVar3 + 0x10b0);
        *(undefined4 *)(iVar3 + 0x10c4) = *(undefined4 *)(iVar3 + 0x10b4);
        *(undefined4 *)(iVar3 + 0x10c8) = *(undefined4 *)(iVar3 + 0x10b8);
      } while (iVar4 != 0);
    }
    iVar5 = param_1 + iVar1 * 0x10;
    uVar9 = *(undefined4 *)(param_1 + 0x1200);
    uVar10 = *(undefined4 *)(param_1 + 0x1204);
    uVar11 = *(undefined4 *)(param_1 + 0x1208);
    *(undefined4 *)(iVar5 + 0x10bc) = *(undefined4 *)(param_1 + 0x11fc);
    *(undefined4 *)(iVar5 + 0x10c0) = uVar9;
    *(undefined4 *)(iVar5 + 0x10c4) = uVar10;
    *(undefined4 *)(iVar5 + 0x10c8) = uVar11;
    param_3 = iVar1;
  }
  return param_3;
}

