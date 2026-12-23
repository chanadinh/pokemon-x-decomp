/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined1 FUN_10869eb8(int param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  uVar4 = (uint)*(byte *)(param_1 + 0x152);
  if (uVar4 != 0) {
    uVar1 = uVar4 & 1;
    uVar2 = 0;
    if ((*(byte *)(param_1 + 0x152) & 1) != 0) {
      do {
        if (*(ushort *)(param_1 + uVar2 * 0xe + 0x11c) == param_2) {
          return *(undefined1 *)(param_1 + uVar2 * 0xe + 0x11e);
        }
        uVar2 = uVar2 + 1;
      } while (uVar2 < uVar1);
    }
    for (; uVar1 < uVar4; uVar1 = uVar1 + 2) {
      iVar3 = param_1 + uVar1 * 0xe;
      if (*(ushort *)(iVar3 + 0x11c) == param_2) {
        return *(undefined1 *)(param_1 + uVar1 * 0xe + 0x11e);
      }
      if (*(ushort *)(iVar3 + 0x12a) == param_2) {
        return *(undefined1 *)(param_1 + uVar1 * 0xe + 300);
      }
    }
  }
  return 0;
}

