/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

uint FUN_108743a8(int param_1)

{
  int iVar1;
  byte bVar2;
  undefined4 uVar3;
  uint uVar4;
  
  uVar3 = FUN_108620d4();
  switch(uVar3) {
  case 6:
  case 7:
    return 6;
  case 8:
    return (uint)*(ushort *)(param_1 + 0xf6);
  case 9:
    return (uint)*(ushort *)(param_1 + 0xf8);
  case 10:
    return (uint)*(ushort *)(param_1 + 0xfa);
  case 0xb:
    return (uint)*(ushort *)(param_1 + 0xfc);
  case 0xc:
    return (uint)*(ushort *)(param_1 + 0xfe);
  }
  uVar3 = FUN_108620d4(param_1,uVar3);
  switch(uVar3) {
  default:
    FUN_10800394(0,0);
    return 0;
  case 1:
    return (int)*(char *)(param_1 + 0x104);
  case 2:
    return (int)*(char *)(param_1 + 0x105);
  case 3:
    return (int)*(char *)(param_1 + 0x106);
  case 4:
    return (int)*(char *)(param_1 + 0x107);
  case 5:
    return (int)*(char *)(param_1 + 0x108);
  case 6:
    return (int)*(char *)(param_1 + 0x109);
  case 7:
    return (int)*(char *)(param_1 + 0x10a);
  case 8:
    uVar4 = FUN_108743a8(param_1,uVar3);
    bVar2 = *(byte *)(param_1 + 0x104);
    break;
  case 9:
    uVar4 = FUN_108743a8(param_1,uVar3);
    bVar2 = *(byte *)(param_1 + 0x105);
    break;
  case 10:
    uVar4 = FUN_108743a8(param_1,uVar3);
    bVar2 = *(byte *)(param_1 + 0x106);
    break;
  case 0xb:
    uVar4 = FUN_108743a8(param_1,uVar3);
    bVar2 = *(byte *)(param_1 + 0x107);
    break;
  case 0xc:
    uVar4 = FUN_108743a8(param_1,uVar3);
    bVar2 = *(byte *)(param_1 + 0x108);
    break;
  case 0xd:
    return (uint)*(ushort *)(param_1 + 0x10);
  case 0xe:
    return (uint)*(ushort *)(param_1 + 0xe);
  case 0xf:
    return (uint)*(byte *)(param_1 + 0x18);
  case 0x11:
    if ((*(uint *)(param_1 + 0x5c) & 7) != 0) {
      return 0;
    }
  case 0x10:
    return (uint)*(ushort *)(param_1 + 0x14e);
  case 0x12:
    return (uint)*(byte *)(param_1 + 0x103);
  case 0x13:
    return *(uint *)(param_1 + 8);
  case 0x14:
    return (uint)*(byte *)(param_1 + 0x1a);
  }
  if (0xc < bVar2) {
    FUN_10800394(0,0);
    return uVar4 & 0xffff;
  }
  iVar1 = (uint)bVar2 * 2;
  uVar4 = thunk_FUN_0015e958((uint)(byte)(&DAT_108d2280)[iVar1] * (uVar4 & 0xffff) & 0xffff,
                             (&DAT_108d2281)[iVar1]);
  return uVar4;
}

