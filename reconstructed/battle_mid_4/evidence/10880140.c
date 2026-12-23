/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 switchD_108a0fbc::caseD_2e(int param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = FUN_1085dc68(param_1,*param_2);
  iVar2 = FUN_108707d4(*(undefined4 *)(param_1 + 8),uVar1);
  if (*(short *)(iVar2 + 0x12) != 0) {
    uVar1 = thunk_FUN_00427f5c(DAT_108fca5c,*(short *)(iVar2 + 0x12),2);
    return uVar1;
  }
  return 0;
}

