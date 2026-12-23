/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_108c76b0(int param_1,int param_2,int *param_3,uint param_4)

{
  byte bVar1;
  bool bVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  if (**(char **)(param_1 + 0x10) != '\x03') {
    return;
  }
  uVar6 = (uint)*(byte *)(param_2 + 0x19);
  uVar5 = 0;
  do {
    if ((byte)(&DAT_108d10db)[uVar5] <= uVar6 && uVar6 <= ((byte)(&DAT_108d10db)[uVar5] + 5 & 0xff))
    goto LAB_108c7724;
    uVar5 = uVar5 + 1 & 0xff;
  } while (uVar5 < 4);
  FUN_10800394(0,0,0,param_4,param_4 & 0xffffff00);
  uVar5 = 0;
LAB_108c7724:
  uVar7 = 0;
  iVar4 = uVar6 - (byte)(&DAT_108d10db)[uVar5];
  if (iVar4 < 0) {
    FUN_10800394(0,0);
    iVar4 = 0;
  }
  uVar3 = (uint)*(byte *)(param_1 + 0x815);
  if ((uVar5 == uVar3) || ((uVar3 + 2 & 3) == uVar5)) {
    bVar2 = true;
    if (uVar3 == uVar5) goto LAB_108c777c;
  }
  else {
    bVar2 = false;
    if (uVar5 < 2) goto LAB_108c777c;
  }
  uVar7 = 3;
LAB_108c777c:
  uVar5 = (uVar7 & 0xff) + iVar4;
  uVar7 = uVar5 & 0xff;
  if (5 < (uVar5 & 0xff)) {
    FUN_10800394(0,0);
    uVar7 = 5;
  }
  if (bVar2) {
    iVar4 = *(int *)(param_1 + 0x10) + 0x18c;
  }
  else {
    iVar4 = *(int *)(param_1 + 0x10) + 0x1c8;
  }
  *(undefined2 *)(iVar4 + uVar7 * 10) = *(undefined2 *)(param_2 + 0xc);
  *(ushort *)(iVar4 + uVar7 * 10 + 2) = (ushort)*(byte *)(param_2 + 0x153);
  if (param_3 != (int *)0x0) {
    bVar1 = *(byte *)(*param_3 + 0x19);
    if ((uVar6 == 0x1f || bVar1 == 0x1f) || (0xb < uVar6 != 0xb < bVar1)) {
      *(undefined2 *)(iVar4 + uVar7 * 10 + 6) = *(undefined2 *)(*param_3 + 0xc);
      *(ushort *)(iVar4 + uVar7 * 10 + 8) = (ushort)*(byte *)(*param_3 + 0x153);
      *(short *)(iVar4 + uVar7 * 10 + 4) = (short)param_3[1];
      return;
    }
  }
  *(undefined2 *)(iVar4 + uVar7 * 10 + 6) = 0;
  *(undefined2 *)(iVar4 + uVar7 * 10 + 8) = 0;
  *(undefined2 *)(iVar4 + uVar7 * 10 + 4) = 0;
  return;
}

