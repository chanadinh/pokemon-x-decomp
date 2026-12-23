/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

bool switchD_108a0fbc::caseD_3e(int param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar1 = FUN_1085dc68(param_1,*param_2);
  FUN_108707d4(*(undefined4 *)(param_1 + 8),uVar1);
  uVar2 = param_2[1];
  uVar3 = FUN_108a08f0(param_1,*param_2);
  return uVar3 == (uVar2 & 0xff);
}

