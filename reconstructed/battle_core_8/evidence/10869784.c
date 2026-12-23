/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10869784(int param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  uVar2 = (uint)*(byte *)(param_1 + 0x6e);
  uVar1 = 0;
  if (uVar2 != 0) {
    while (*(int *)(param_1 + uVar1 * 4) != param_2) {
      uVar1 = uVar1 + 1;
      if (uVar2 <= uVar1) {
        return;
      }
    }
    if ((uVar1 + 1 < uVar2) && (0 < (int)((uVar2 - uVar1) + -1))) {
      uVar2 = ~((uVar2 - uVar1) - 2) & 1;
      if (uVar2 == 1) {
        *(undefined4 *)(param_1 + uVar1 * 4) = *(undefined4 *)(param_1 + uVar1 * 4 + 4);
      }
      uVar3 = (uint)(uVar2 == 1);
      if (uVar2 < (*(byte *)(param_1 + 0x6e) - uVar1) - 1) {
        do {
          iVar5 = uVar1 + uVar3;
          uVar2 = uVar2 + 2;
          iVar4 = uVar1 + uVar3 + 1;
          uVar3 = uVar3 + 2;
          *(undefined4 *)(param_1 + iVar5 * 4) = *(undefined4 *)(param_1 + iVar5 * 4 + 4);
          *(undefined4 *)(param_1 + iVar4 * 4) = *(undefined4 *)(param_1 + iVar4 * 4 + 4);
        } while (uVar2 < (*(byte *)(param_1 + 0x6e) - uVar1) - 1);
      }
    }
    *(char *)(param_1 + 0x6e) = *(char *)(param_1 + 0x6e) + -1;
    *(char *)(param_1 + 0x70) = *(char *)(param_1 + 0x70) + -1;
  }
  return;
}

