/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080c354(int param_1,undefined4 param_2,uint *param_3)

{
  undefined4 *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  uVar2 = *param_3;
  uVar3 = param_3[2];
  iVar5 = *(int *)(param_1 + 8);
  uVar4 = param_3[1] & 0xff;
  if (0x17 < (uVar2 & 0xff)) {
    FUN_10800394(0,0);
  }
  iVar5 = iVar5 + (uVar2 & 0xff) * 4;
  if (*(int *)(iVar5 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  puVar1 = *(undefined4 **)(iVar5 + 0x84);
  if (*(char *)((int)puVar1 + uVar4 * 0xe + 0x122) == '\0') {
    iVar5 = (uint)*(byte *)((int)puVar1 + uVar4 * 0xe + 0x118) - (uVar3 & 0xff);
    if (iVar5 < 0) {
      iVar5 = 0;
    }
    *(char *)((int)puVar1 + uVar4 * 0xe + 0x118) = (char)iVar5;
    thunk_FUN_0039da44(*puVar1);
  }
  return 1;
}

