/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080c074(int *param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = *param_1;
  uVar2 = *(undefined4 *)(*(int *)(iVar1 + 0x10) + 0x40);
  *(undefined1 *)(iVar1 + 0x7d8) = 1;
  *(undefined1 *)(iVar1 + 0x7d9) = 1;
  *(undefined4 *)(iVar1 + 0x7e0) = uVar2;
  thunk_FUN_004239c0(10);
  return 1;
}

