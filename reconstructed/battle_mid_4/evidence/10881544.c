/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined1 switchD_108a0fbc::caseD_38(int param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = FUN_1085dc68(param_1,*param_2);
  iVar2 = FUN_108707d4(*(undefined4 *)(param_1 + 8),uVar1);
  return *(undefined1 *)(iVar2 + 0x170);
}

