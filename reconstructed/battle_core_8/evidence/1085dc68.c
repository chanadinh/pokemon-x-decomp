/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

/* WARNING: Removing unreachable block (ram,0x1085dd48) */
/* WARNING: Removing unreachable block (ram,0x1085dd54) */
/* WARNING: Removing unreachable block (ram,0x1085dd64) */
/* WARNING: Removing unreachable block (ram,0x1085dd6c) */

uint FUN_1085dc68(int *param_1,int param_2)

{
  char cVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  
  if (param_2 == 0) {
    uVar3 = (uint)*(byte *)((int)param_1 + 0xc3);
  }
  else if (param_2 == 1) {
    uVar3 = (uint)*(byte *)((int)param_1 + 0xc2);
  }
  else if (param_2 == 2 || param_2 == 3) {
    cVar1 = (char)param_1[6];
    if (param_2 == 3) {
      bVar2 = *(byte *)((int)param_1 + 0xc2);
    }
    else {
      bVar2 = *(byte *)((int)param_1 + 0xc3);
    }
    uVar3 = (uint)bVar2;
    if ((cVar1 == '\x01' || cVar1 == '\x02') || (cVar1 == '\x04')) {
      iVar4 = *param_1;
      uVar6 = uVar3 & 1;
      switch(*(undefined1 *)(*(int *)(iVar4 + 0x10) + 1)) {
      case 0:
      case 3:
        goto switchD_1085dd0c_caseD_0;
      case 1:
        return uVar3 + 2 & 3;
      case 2:
        if (uVar3 != 2 && uVar3 != 3) {
          if ((bVar2 & 1) == 0) {
            uVar3 = 2;
          }
          else {
            uVar3 = 4;
          }
          return uVar3;
        }
        uVar3 = 0;
        if (1 < uVar6) {
          FUN_10800394(0,0);
        }
LAB_1085de34:
        return uVar6 + uVar3 * 2 & 0xff;
      case 4:
        if (9 < uVar3) {
          FUN_10800394(0,0);
        }
        uVar5 = (uint)*(byte *)(*(int *)(iVar4 + (uint)*(byte *)(iVar4 + uVar3 + 0x7ec) * 4 + 0x828)
                               + 0xbc);
        if (1 < uVar5) {
          uVar3 = (bVar2 >> 1) + 1;
          if (uVar5 <= uVar3) {
            uVar3 = uVar3 - uVar5 & 0xff;
          }
          if (1 < uVar6) {
            FUN_10800394(0,0);
          }
          if (4 < uVar3) {
            FUN_10800394(0,0);
          }
          goto LAB_1085de34;
        }
switchD_1085dd0c_caseD_0:
        return uVar3;
      default:
        FUN_10800394(0,0);
        return uVar3;
      }
    }
  }
  else {
    FUN_10800394(0,0);
    uVar3 = (uint)*(byte *)((int)param_1 + 0xc2);
  }
  return uVar3;
}

