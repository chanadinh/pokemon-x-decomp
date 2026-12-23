/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_108c5df4(int *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  
  iVar1 = (**(code **)(*param_1 + 0x98))(param_1);
  if (iVar1 != 0) {
    param_4 = param_1[0x2c];
  }
  if (iVar1 == 0 || param_4 == 0) {
    return;
  }
  FUN_00458c98(param_4,*(undefined4 *)(param_1[0x1a] + 0x7c),*(undefined4 *)(param_1[0x1a] + 0x1f0))
  ;
  return;
}

