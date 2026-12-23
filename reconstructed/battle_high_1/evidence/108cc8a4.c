/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_108cc8a4(int param_1)

{
  if (*(int **)(param_1 + 0x34) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x34) + 4))();
  }
  if (*(int **)(param_1 + 0x38) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x38) + 4))();
  }
  if (*(int **)(param_1 + 0x3c) != (int *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x108cc8f4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(**(int **)(param_1 + 0x3c) + 4))();
    return;
  }
  return;
}

