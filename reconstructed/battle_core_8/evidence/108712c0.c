/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_108712c0(char *param_1,int param_2,uint param_3,ushort param_4)

{
  char *pcVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  if (*(int *)(param_1 + param_2 * 4 + 0x274) != 0) {
    return 0;
  }
  if (*param_1 != '\0') {
    iVar2 = FUN_108bc690(param_2,param_4 & 0xff);
    *(int *)(param_1 + param_2 * 4 + 0xc) = iVar2;
    if (iVar2 == 0) {
      return 0;
    }
  }
  uVar3 = 0;
  pcVar1 = param_1 + param_2 * 4 + 100;
  pcVar1[0] = '\0';
  pcVar1[1] = '\0';
  pcVar1[2] = '\0';
  pcVar1[3] = '\0';
  pcVar1 = param_1 + param_2 * 4 + 0x274;
  pcVar1[0] = '\x01';
  pcVar1[1] = '\0';
  pcVar1[2] = '\0';
  pcVar1[3] = '\0';
  *(uint *)(param_1 + param_2 * 4 + 0x38) = param_3;
  pcVar1 = param_1 + param_2 * 4 + 0x248;
  pcVar1[0] = '\0';
  pcVar1[1] = '\0';
  pcVar1[2] = '\0';
  pcVar1[3] = '\0';
  *(ushort *)(param_1 + param_2 * 2 + 0x2a0) = param_4;
  iVar2 = 0;
  do {
    iVar4 = iVar2 + 1;
    uVar3 = uVar3 + 2;
    pcVar1 = param_1 + iVar2 * 4 + param_2 * 0x28 + 0x90;
    pcVar1[0] = '\x1f';
    pcVar1[1] = '\0';
    pcVar1[2] = '\0';
    pcVar1[3] = '\0';
    iVar2 = iVar2 + 2;
    pcVar1 = param_1 + iVar4 * 4 + param_2 * 0x28 + 0x90;
    pcVar1[0] = '\x1f';
    pcVar1[1] = '\0';
    pcVar1[2] = '\0';
    pcVar1[3] = '\0';
  } while (uVar3 < 10);
  if ((param_3 & 7) == 3) {
    param_3 = param_3 << 0x17;
  }
  else {
    if ((param_3 & 7) != 4) {
      return 1;
    }
    param_3 = param_3 << 0x11;
  }
  if (param_3 >> 0x1a != 0x1f) {
    FUN_1086f878(param_1,param_2);
  }
  return 1;
}

