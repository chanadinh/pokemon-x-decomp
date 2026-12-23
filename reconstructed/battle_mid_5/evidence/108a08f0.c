/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

char FUN_108a08f0(int param_1,int param_2)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  char cVar4;
  char cVar5;
  undefined4 uVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  undefined4 local_30;
  char local_2c [8];
  
  uVar6 = FUN_1085dc68();
  iVar7 = FUN_108707d4(*(undefined4 *)(param_1 + 8),uVar6);
  if (param_2 == 1 || param_2 == 3) {
    cVar4 = FUN_10874420(iVar7,0x11);
    return cVar4;
  }
  cVar4 = FUN_10874420(iVar7,0x11);
  if (((cVar4 != '\x17' && cVar4 != '*') && cVar4 != 'G') &&
     (*(char *)((int)&DAT_10b07a8e + (uint)*(byte *)(iVar7 + 0x19)) == '\0')) {
    iVar9 = 0;
    local_30 = 0x1c1b1a;
    uVar3 = *(undefined2 *)(iVar7 + 0xc);
    uVar1 = *(undefined1 *)(iVar7 + 0x153);
    uVar8 = 0;
    do {
      uVar2 = *(undefined1 *)((int)&local_30 + uVar8);
      thunk_FUN_00167e2c(uVar3,uVar1);
      cVar5 = thunk_FUN_00167e18(uVar2);
      if (cVar5 != '\0') {
        local_2c[iVar9] = cVar5;
        iVar9 = iVar9 + 1;
      }
      uVar8 = uVar8 + 1;
    } while (uVar8 < 3);
    if (iVar9 != 0) {
      iVar7 = thunk_FUN_0045a908(iVar9);
      cVar4 = local_2c[iVar7];
    }
  }
  return cVar4;
}

