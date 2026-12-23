/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 switchD_108a0fbc::caseD_1e(int param_1,uint *param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = *param_2 & 0xff;
  uVar1 = FUN_10863d44(*(undefined4 *)(param_1 + 4),*(undefined1 *)(*(int *)(param_1 + 0x1c) + 0x19)
                       ,*(undefined1 *)(*(int *)(param_1 + 0x20) + 0x19),
                       *(undefined2 *)(param_1 + 0xc6));
  if (uVar2 == 5) {
    if (5 < uVar1) {
      return 0;
    }
  }
  else if (uVar2 == 9) {
    if (uVar1 < 9) {
      return 0;
    }
  }
  else if (uVar1 != uVar2) {
    return 0;
  }
  return 1;
}

