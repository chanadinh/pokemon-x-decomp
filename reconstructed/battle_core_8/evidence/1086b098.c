/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_1086b098(int param_1,int param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  undefined4 uVar2;
  
  if ((param_4 != 0) && (iVar1 = thunk_FUN_0039f0bc(param_3), iVar1 != 0)) {
    *(byte *)(param_2 + 0x16c) = *(byte *)(param_2 + 0x16c) | 1;
    FUN_1086c22c(*(undefined4 *)(param_1 + 0xc),0x1f,*(undefined1 *)(param_2 + 0x19),0);
  }
  uVar2 = FUN_1086b284();
  FUN_1086bb84();
  FUN_1086bac0(2,*(undefined1 *)(param_2 + 0x19));
  FUN_1086bac0(0x2e,param_3);
  FUN_1086bac0(0x52,param_4);
  FUN_1086b9a4(param_1,0x9b);
  FUN_1086b880();
  *(undefined4 *)(param_1 + 0x437c) = uVar2;
  return;
}

