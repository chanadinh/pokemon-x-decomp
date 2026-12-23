/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10865118(int param_1,int param_2,uint param_3,uint param_4)

{
  undefined1 uVar1;
  uint uVar2;
  
  uVar1 = *(undefined1 *)(param_2 + 0x19);
  if (param_3 < 6) {
    uVar2 = 1;
    do {
      *(undefined4 *)(param_2 + uVar2 * 4 + 0x1c) = 0;
      *(undefined1 *)(param_2 + uVar2 + 0xb4) = 0;
      if ((uVar2 & 0xffff) == 2) {
        *(undefined4 *)(param_2 + 0x40) = 0;
        *(undefined1 *)(param_2 + 0xbd) = 0;
      }
      uVar2 = uVar2 + 1;
    } while (uVar2 < 6);
  }
  *(uint *)(param_2 + param_3 * 4 + 0x1c) = param_4;
  *(undefined1 *)(param_2 + param_3 + 0xb4) = 0;
  uVar2 = FUN_1086c22c(*(undefined4 *)(param_1 + 0xc),0x10,uVar1,param_3 & 0xff,param_4);
  if (5 < param_3) {
    return;
  }
  if (param_3 == 5) {
    uVar2 = param_4 & 7;
  }
  if ((param_3 == 5 && uVar2 == 1) && ((param_4 & 0x1f8) == 0x78)) {
    param_3 = 6;
  }
  FUN_1086c22c(*(undefined4 *)(param_1 + 0xc),0x3c,uVar1,param_3 & 0xff);
  return;
}

