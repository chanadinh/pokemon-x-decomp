/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080bb98(int param_1,undefined4 param_2,undefined4 param_3,undefined1 *param_4)

{
  int iVar1;
  ushort *puVar2;
  uint uVar3;
  undefined1 *local_18;
  
  local_18 = param_4;
  iVar1 = FUN_10874810(*(undefined4 *)(param_1 + 0x54),&local_18);
  puVar2 = *(ushort **)(param_1 + 0x18);
  if ((puVar2 != (ushort *)0x0) && ((char)puVar2[1] == '\0')) {
    uVar3 = (uint)*puVar2 + iVar1 + -1;
    if (uVar3 < 0xc01) {
      thunk_FUN_00300ef8((int)puVar2 + *puVar2 + 4,local_18 + 1);
      *puVar2 = (ushort)uVar3;
    }
    else {
      *(undefined1 *)(puVar2 + 1) = 1;
    }
  }
  if (*(int *)(param_1 + 0xc4) != 0) {
    FUN_10811714(*(int *)(param_1 + 0xc4),local_18,iVar1);
    *(undefined1 *)(param_1 + 0x97) = *local_18;
  }
  return 1;
}

