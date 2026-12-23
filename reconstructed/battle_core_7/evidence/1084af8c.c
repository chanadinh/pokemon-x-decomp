/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_1084af8c(int param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  iVar1 = FUN_1086c2cc(param_1 + 0x120c);
  if (iVar1 != 10) {
    iVar1 = *(int *)(param_1 + 8);
    if (0x17 < param_2) {
      FUN_10800394(0,0);
    }
    iVar1 = iVar1 + param_2 * 4;
    if (*(int *)(iVar1 + 0x84) == 0) {
      FUN_10800394(0,0);
    }
    iVar1 = *(int *)(iVar1 + 0x84);
    FUN_1086c22c(*(undefined4 *)(param_1 + 0xc),0x38,param_2,0,param_4);
    FUN_1086b5e0(*(undefined4 *)(param_1 + 0xc),0x6a,0x46b,*(undefined1 *)(iVar1 + 0x19),0xffff0000)
    ;
  }
  return;
}

