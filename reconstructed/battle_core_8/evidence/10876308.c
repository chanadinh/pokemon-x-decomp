/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10876308(int param_1,undefined1 param_2)

{
  int iVar1;
  code *UNRECOVERED_JUMPTABLE;
  bool bVar2;
  
  if (*(char *)(param_1 + 0x694) == '\x03') {
    *(undefined1 *)(param_1 + 0x694) = param_2;
    iVar1 = (uint)*(byte *)(param_1 + 0x694) * 0x18;
    UNRECOVERED_JUMPTABLE = (code *)(&DAT_108d6b98 + iVar1);
    bVar2 = (*(uint *)(&DAT_108d6b9c + iVar1) & 1) == 0;
    if (bVar2) {
      UNRECOVERED_JUMPTABLE = *(code **)UNRECOVERED_JUMPTABLE;
    }
    if (!bVar2) {
      UNRECOVERED_JUMPTABLE =
           *(code **)(*(int *)(param_1 + ((int)*(uint *)(&DAT_108d6b9c + iVar1) >> 1)) +
                     *(int *)UNRECOVERED_JUMPTABLE);
    }
                    /* WARNING: Could not recover jumptable at 0x10876354. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*UNRECOVERED_JUMPTABLE)();
    return;
  }
  return;
}

