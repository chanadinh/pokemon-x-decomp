/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_108c78c0(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_10873164();
  if (iVar1 != 10) {
    uVar2 = FUN_10872954(param_1,iVar1);
    return uVar2;
  }
  return 0xff;
}

