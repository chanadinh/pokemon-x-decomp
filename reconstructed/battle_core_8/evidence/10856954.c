/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10856954(int param_1)

{
  if (*(char *)(param_1 + 0xa0) == '\x01') {
    *(undefined1 *)(param_1 + 0xa0) = 0;
    *(undefined4 *)(param_1 + 0x88) = 0;
    *(undefined1 *)(param_1 + 0x93) = 0;
    if (*(int **)(param_1 + 0x7c) != (int *)0x0) {
      (**(code **)(**(int **)(param_1 + 0x7c) + 4))();
      *(undefined4 *)(param_1 + 0x7c) = 0;
    }
    if (*(int **)(param_1 + 0x80) != (int *)0x0) {
      (**(code **)(**(int **)(param_1 + 0x80) + 4))();
      *(undefined4 *)(param_1 + 0x80) = 0;
    }
    if (*(int **)(param_1 + 0x84) != (int *)0x0) {
      (**(code **)(**(int **)(param_1 + 0x84) + 4))();
      *(undefined4 *)(param_1 + 0x84) = 0;
    }
    *(undefined1 *)(param_1 + 8) = 1;
  }
  return;
}

