/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

uint FUN_10872954(int param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = param_2 >> 1;
  uVar2 = ~(param_2 ^ *(byte *)(param_1 + 0x816)) & 1;
  switch(*(undefined1 *)(*(int *)(param_1 + 0x10) + 1)) {
  case 0:
    break;
  case 1:
    return (uint)(byte)(&UNK_108d1d00)[uVar1 + uVar2 * 5];
  case 2:
  case 3:
    return (uint)(byte)(&UNK_108d1d0a)[uVar1 + uVar2 * 5];
  case 4:
    if (uVar2 == 0) {
      return uVar1 + 1 & 0xff;
    }
    goto LAB_108729b0;
  default:
    FUN_10800394(0,0);
  }
  if (uVar2 == 0) {
    uVar1 = 1;
  }
  else {
LAB_108729b0:
    uVar1 = 0;
  }
  return uVar1;
}

