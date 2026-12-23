/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080daec(int param_1,undefined4 param_2,uint *param_3)

{
  ushort uVar1;
  uint uVar2;
  short sVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  
  uVar4 = *param_3;
  iVar7 = *(int *)(param_1 + 8);
  if (0x17 < (uVar4 & 0xff)) {
    FUN_10800394(0,0);
  }
  iVar7 = iVar7 + (uVar4 & 0xff) * 4;
  if (*(int *)(iVar7 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  iVar7 = *(int *)(iVar7 + 0x84);
  uVar4 = param_3[1];
  uVar5 = param_3[2];
  uVar6 = param_3[3];
  uVar2 = param_3[4];
  uVar1 = *(ushort *)(iVar7 + 0x160);
  *(short *)(iVar7 + 0x162) = (short)param_3[5];
  *(short *)(iVar7 + 0x160) = (short)uVar2;
  *(char *)(iVar7 + 0x15e) = (char)uVar4;
  *(char *)(iVar7 + 0x157) = (char)uVar6;
  if ((uint)uVar1 == (uVar2 & 0xffff)) {
    if (uVar5 != 0) {
      sVar3 = *(short *)(iVar7 + 0x15c) + 1;
    }
    else {
      sVar3 = 0;
    }
    *(short *)(iVar7 + 0x15c) = sVar3;
  }
  else {
    *(ushort *)(iVar7 + 0x15c) = (ushort)(uVar5 != 0);
  }
  return 1;
}

