/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_108c5cc8(int *param_1)

{
  char cVar1;
  int iVar2;
  
  iVar2 = (**(code **)(*param_1 + 0x98))(param_1);
  cVar1 = '\0';
  if (iVar2 != 0) {
    cVar1 = (char)param_1[0x19];
  }
  if (iVar2 != 0 && cVar1 != '\0') {
    thunk_FUN_00379ae0(*(undefined4 *)(param_1[0x1a] + 0x1ec),param_1[0x29]);
    *(undefined1 *)(param_1 + 0x19) = 0;
  }
  return;
}

