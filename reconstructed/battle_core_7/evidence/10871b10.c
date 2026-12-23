/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

char FUN_10871b10(int param_1,uint param_2,uint param_3)

{
  byte bVar1;
  bool bVar2;
  undefined1 local_20;
  
  if (9 < param_2) {
    param_3 = 0;
    FUN_10800394(0,0);
  }
  bVar1 = *(byte *)(param_1 + param_2 + 0x7ec);
  if (bVar1 == 4) {
    local_20 = '\0';
  }
  else {
    bVar2 = param_2 != 0;
    if (bVar2) {
      param_3 = (uint)bVar1;
    }
    local_20 = '\0';
    while (bVar2) {
      param_2 = param_2 - 1 & 0xff;
      if (*(byte *)(param_1 + param_2 + 0x7ec) == param_3) {
        local_20 = local_20 + '\x01';
      }
      bVar2 = param_2 != 0;
    }
  }
  return local_20;
}

