/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080c244(int param_1,undefined4 param_2,uint *param_3)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  uVar2 = *param_3;
  iVar4 = *(int *)(param_1 + 8);
  if (0x17 < (uVar2 & 0xff)) {
    FUN_10800394(0,0);
  }
  iVar4 = iVar4 + (uVar2 & 0xff) * 4;
  if (*(int *)(iVar4 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  iVar4 = *(int *)(iVar4 + 0x84);
  uVar2 = param_3[1];
  uVar3 = (uint)*(byte *)(iVar4 + 0x155);
  if ((int)uVar2 < 1) {
    if (uVar3 != 0) {
      if ((int)-uVar2 < (int)uVar3) {
        cVar1 = *(byte *)(iVar4 + 0x155) + (char)uVar2;
      }
      else {
        cVar1 = '\0';
      }
      *(char *)(iVar4 + 0x155) = cVar1;
    }
  }
  else if ((uVar3 < 3) &&
          (*(char *)(iVar4 + 0x155) = (char)(uVar2 + uVar3), 3 < (uVar2 + uVar3 & 0xff))) {
    *(undefined1 *)(iVar4 + 0x155) = 3;
  }
  return 1;
}

