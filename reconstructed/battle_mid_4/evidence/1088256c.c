/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

bool switchD_108a0fbc::caseD_5f(int param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = FUN_1085dc68(param_1,*param_2);
  uVar1 = FUN_108707d4(*(undefined4 *)(param_1 + 8),uVar1);
  iVar2 = FUN_10874420(uVar1,8);
  iVar3 = FUN_10874420(uVar1,10);
  return iVar2 != iVar3;
}

