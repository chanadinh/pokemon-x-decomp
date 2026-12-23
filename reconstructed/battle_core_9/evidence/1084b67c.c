/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1084b67c(int param_1,uint param_2,uint param_3,int param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = *(int *)(param_1 + 8);
  if (0x17 < param_2) {
    FUN_10800394(0,0);
  }
  iVar4 = iVar4 + param_2 * 4;
  if (*(int *)(iVar4 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  iVar5 = *(int *)(iVar4 + 0x84);
  iVar4 = *(int *)(param_1 + 8);
  if (0x17 < param_3) {
    FUN_10800394(0,0);
  }
  iVar4 = iVar4 + param_3 * 4;
  if (*(int *)(iVar4 + 0x84) == 0) {
    FUN_10800394(0,0);
  }
  iVar4 = *(int *)(iVar4 + 0x84);
  if ((*(char *)(*(int *)(*(int *)(param_1 + 4) + 0x10) + 1) == '\x02') &&
     ((param_4 == 0 || (iVar1 = thunk_FUN_0039df44(param_4,0xb), iVar1 == 0)))) {
    uVar2 = FUN_10873164(*(undefined4 *)(param_1 + 4),*(undefined4 *)(param_1 + 8),
                         *(undefined1 *)(iVar5 + 0x19));
    uVar3 = FUN_10873164(*(undefined4 *)(param_1 + 4),*(undefined4 *)(param_1 + 8),
                         *(undefined1 *)(iVar4 + 0x19));
    iVar4 = FUN_108673f8(uVar2,uVar3);
    if (iVar4 == 0) {
      return 1;
    }
  }
  return 0;
}

