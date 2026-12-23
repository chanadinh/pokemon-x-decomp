/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

uint FUN_10871bac(int param_1,uint param_2,int param_3)

{
  byte *pbVar1;
  char cVar2;
  undefined1 uVar3;
  byte bVar4;
  uint uVar5;
  undefined4 uVar6;
  byte *pbVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  byte abStack_30 [24];
  
  iVar10 = *(int *)(param_1 + 8);
  if (0x17 < param_2) {
    FUN_10800394(0,0);
  }
  iVar10 = iVar10 + param_2 * 4;
  if (*(int *)(iVar10 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  iVar8 = *(int *)(iVar10 + 0x84);
  iVar10 = *(int *)(param_1 + 4);
  uVar6 = *(undefined4 *)(param_1 + 8);
  cVar2 = *(char *)(*(int *)(iVar10 + 0x10) + 1);
  uVar5 = FUN_10873164(iVar10,uVar6,*(undefined1 *)(iVar8 + 0x19));
  uVar3 = thunk_FUN_00168bbc(param_3,0x1b);
  if (param_3 == 0xae) {
    iVar9 = FUN_1086f960(iVar8,7);
    if (iVar9 == 0) {
      uVar3 = 7;
    }
    else {
      uVar3 = 0;
    }
  }
  if (cVar2 == '\x04') {
    bVar4 = FUN_1087425c(*(undefined1 *)(iVar8 + 0x19));
    iVar9 = 0;
    bVar4 = bVar4 & 1 ^ 1;
    iVar8 = 0;
    iVar11 = 5;
    pbVar7 = (byte *)(iVar10 + 0x7eb);
    do {
      pbVar1 = pbVar7 + 1;
      pbVar7 = pbVar7 + 2;
      if (*pbVar1 == bVar4) {
        iVar9 = iVar9 + 1;
      }
      if (*pbVar7 == bVar4) {
        iVar8 = iVar8 + 1;
      }
      iVar11 = iVar11 + -1;
    } while (iVar11 != 0);
    if (iVar9 + iVar8 == 1) goto LAB_10871ce8;
  }
  else if (cVar2 == '\0') {
LAB_10871ce8:
    switch(uVar3) {
    case 0:
    case 3:
    case 4:
    case 5:
    case 9:
      uVar5 = FUN_1086de1c(0,uVar5,0);
      return uVar5;
    case 1:
    case 7:
      goto switchD_10871d44_caseD_7;
    default:
      return 10;
    }
  }
  iVar8 = 0;
  if (cVar2 == '\x02') {
    iVar8 = thunk_FUN_0039df44(param_3,0xb);
  }
  switch(uVar3) {
  case 0:
  case 3:
  case 9:
    if (iVar8 == 0) {
      uVar5 = uVar5 | 0x100;
    }
    else {
      uVar5 = uVar5 | 0x600;
    }
    break;
  case 1:
    uVar5 = uVar5 | 0x300;
    break;
  case 2:
    if (iVar8 == 0) {
      uVar5 = uVar5 | 0x400;
    }
    else {
      uVar5 = uVar5 | 0x700;
    }
    break;
  default:
    goto switchD_10871d44_caseD_4;
  case 7:
switchD_10871d44_caseD_7:
    return uVar5;
  }
  iVar8 = FUN_108730a4(iVar10,uVar6,uVar5,abStack_30);
  if (iVar8 != 0) {
    uVar5 = thunk_FUN_00174bb4(DAT_108fca54,iVar8);
    uVar5 = FUN_10873164(iVar10,uVar6,abStack_30[uVar5 & 0xff]);
    return uVar5;
  }
  iVar10 = FUN_108672c0(iVar10,uVar5,abStack_30);
  if (iVar10 != 0) {
    uVar5 = thunk_FUN_00174bb4(DAT_108fca54,iVar10);
    return (uint)abStack_30[uVar5 & 0xff];
  }
switchD_10871d44_caseD_4:
  return 10;
}

