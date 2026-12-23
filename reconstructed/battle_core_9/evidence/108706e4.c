/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_108706e4(int param_1,undefined4 param_2,uint param_3)

{
  uint uVar1;
  byte *pbVar2;
  ushort *puVar3;
  
  puVar3 = (ushort *)(param_1 + 0x10c);
  if (((param_3 != 0) && (*puVar3 < 0x1fe)) &&
     ((uVar1 = *puVar3 + param_3, uVar1 < 0x1ff ||
      (param_3 = (param_3 - uVar1) + 0xfe & 0xff, param_3 != 0)))) {
    switch(param_2) {
    case 0:
      pbVar2 = (byte *)(param_1 + 0x10e);
      break;
    case 1:
      pbVar2 = (byte *)(param_1 + 0x10f);
      break;
    case 2:
      pbVar2 = (byte *)(param_1 + 0x110);
      break;
    case 3:
      pbVar2 = (byte *)(param_1 + 0x112);
      break;
    case 4:
      pbVar2 = (byte *)(param_1 + 0x113);
      break;
    case 5:
      pbVar2 = (byte *)(param_1 + 0x111);
      break;
    default:
      FUN_10800394(0,0);
      pbVar2 = (byte *)0x0;
    }
    if (pbVar2 != (byte *)0x0) {
      uVar1 = *pbVar2 + param_3;
      if (0xfc < uVar1) {
        param_3 = (param_3 - uVar1) + 0xfc & 0xff;
      }
      *pbVar2 = *pbVar2 + (char)param_3;
      *puVar3 = *puVar3 + (short)param_3;
      *(undefined1 *)(param_1 + 0x115) = 1;
    }
  }
  return;
}

