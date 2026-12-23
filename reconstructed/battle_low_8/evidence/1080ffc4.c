/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080ffc4(int param_1,undefined4 param_2,uint *param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  
  uVar1 = *param_3;
  iVar5 = *(int *)(param_1 + 8);
  if (0x17 < (uVar1 & 0xff)) {
    FUN_10800394(0,0);
  }
  iVar5 = iVar5 + (uVar1 & 0xff) * 4;
  if (*(int *)(iVar5 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  uVar1 = param_3[1];
  iVar5 = *(int *)(iVar5 + 0x84);
  if ((uVar1 & 0xff) != 0x1f) {
    uVar2 = 0;
    do {
      iVar3 = iVar5 + uVar2 * 4;
      uVar4 = *(uint *)(iVar3 + 0x1c);
      if ((uVar4 & 7) != 0) {
        if ((uVar4 & 7) == 3) {
          uVar4 = uVar4 << 0x17;
LAB_1081008c:
          uVar4 = uVar4 >> 0x1a;
        }
        else {
          if ((uVar4 & 7) == 4) {
            uVar4 = uVar4 << 0x11;
            goto LAB_1081008c;
          }
          uVar4 = 0x1f;
        }
        if ((uVar4 == (uVar1 & 0xff)) && (*(undefined4 *)(iVar3 + 0x1c) = 0, (uVar2 & 0xffff) == 2))
        {
          *(undefined4 *)(iVar5 + 0x40) = 0;
          *(undefined1 *)(iVar5 + 0xbd) = 0;
        }
      }
      uVar2 = uVar2 + 1;
    } while (uVar2 < 0x26);
  }
  return 1;
}

