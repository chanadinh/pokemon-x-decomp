/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1087168c(int *param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  
  *(undefined2 *)(param_1 + 0xa8) = 0;
  *(undefined2 *)((int)param_1 + 0x2a2) = 0;
  iVar5 = *param_1;
  uVar6 = 0;
  uVar4 = 0;
  if (*(short *)(iVar5 + 0xa4e) != 0) {
    do {
      iVar2 = iVar5 + uVar4 * 2;
      sVar1 = *(short *)(iVar2 + 0xa48);
      if (sVar1 != 0) {
        if ((*(char *)(*(int *)(iVar5 + 0x10) + 0x4b) == '\x01') ||
           (iVar3 = thunk_FUN_004348c8(*(undefined4 *)(*(int *)(iVar5 + 0x10) + 0x80),sVar1,1,0),
           iVar3 == 0)) {
          *(undefined2 *)(iVar2 + 0xa48) = 0;
        }
        else {
          uVar6 = 1;
        }
      }
      uVar4 = uVar4 + 1;
    } while (uVar4 < *(ushort *)(iVar5 + 0xa4e));
  }
  return uVar6;
}

