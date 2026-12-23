/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_108577b4(int *param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  uVar2 = 0;
  do {
    if (param_1[uVar2 + 0x1e6] != 0) {
      if (*(char *)(*param_1 + 0x877) != '\0') {
        uVar4 = uVar2 & 0xff;
        iVar1 = (**(code **)(*(int *)*param_1 + 0x44))();
        if (iVar1 != 4) {
          uVar4 = uVar2 & 1;
        }
        if (uVar4 != 0) goto LAB_10857838;
      }
      iVar3 = param_1[uVar2 + 0x1e6];
      iVar1 = FUN_1085f844(*(undefined4 *)(iVar3 + 0xc));
      if ((iVar1 == 0) || (*(int *)(iVar3 + 0x3c) != 0)) {
        *(undefined1 *)(iVar3 + 0x35) = 0;
      }
    }
LAB_10857838:
    uVar2 = uVar2 + 1;
    if (5 < (int)uVar2) {
      return;
    }
  } while( true );
}

