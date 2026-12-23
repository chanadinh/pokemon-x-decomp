/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_1082ad20(undefined4 *param_1,uint param_2,uint param_3)

{
  byte bVar1;
  char cVar2;
  
  if (*(byte *)((int)param_1 + 0x152) <= param_2) {
    FUN_10800394(0,0);
  }
  bVar1 = *(byte *)((int)param_1 + param_2 * 0xe + 0x11e);
  if (bVar1 < param_3) {
    cVar2 = '\0';
  }
  else {
    cVar2 = bVar1 - (char)param_3;
  }
  *(char *)((int)param_1 + param_2 * 0xe + 0x11e) = cVar2;
  if (*(char *)((int)param_1 + param_2 * 0xe + 0x122) == '\0') {
    return;
  }
  *(undefined1 *)((int)param_1 + param_2 * 0xe + 0x118) =
       *(undefined1 *)((int)param_1 + param_2 * 0xe + 0x11e);
  thunk_FUN_0039da44(*param_1,param_2);
  return;
}

