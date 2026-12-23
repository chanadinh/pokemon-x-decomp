/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined2 FUN_10874810(int param_1,undefined4 *param_2)

{
  undefined2 *puVar1;
  
  if ((*(byte *)(param_1 + 0x1783) & 0xf0) == 0) {
    puVar1 = (undefined2 *)(param_1 + 8);
  }
  else {
    if (DAT_10b07ae9 == '\0') {
      FUN_10800394(0,0);
    }
    puVar1 = &DAT_10b07e14;
    if (DAT_10b09588 == 0) {
      puVar1 = (undefined2 *)0x0;
    }
  }
  *param_2 = puVar1 + 2;
  return puVar1[1];
}

