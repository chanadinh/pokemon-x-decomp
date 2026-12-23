/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10808d18(int param_1,undefined4 param_2,uint *param_3)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  
  uVar2 = *param_3;
  uVar4 = param_3[1];
  iVar5 = *(int *)(param_1 + 8);
  if (0x17 < (uVar2 & 0xff)) {
    FUN_10800394(0,0);
  }
  iVar5 = iVar5 + (uVar2 & 0xff) * 4;
  if (*(int *)(iVar5 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  iVar3 = *(int *)(iVar5 + 0x84);
  iVar5 = iVar3 + (uVar4 & 0xff) * 0xe;
  if ((*(byte *)(iVar5 + 0x121) & 0xf0) == 0) {
    *(byte *)(iVar5 + 0x121) = *(byte *)(iVar5 + 0x121) & 0xf | 0x10;
    *(char *)(iVar3 + 0x156) = *(char *)(iVar3 + 0x156) + '\x01';
  }
  bVar1 = *(byte *)(iVar5 + 0x121);
  *(byte *)(iVar5 + 0x121) = bVar1 & 0xf0 | 1;
  if (*(char *)(iVar5 + 0x122) != '\0') {
    *(byte *)(iVar5 + 0x11b) = bVar1 & 0xf0 | 1;
  }
  return 1;
}

