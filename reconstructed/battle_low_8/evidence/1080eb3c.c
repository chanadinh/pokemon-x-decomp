/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080eb3c(int param_1)

{
  char cVar1;
  uint uVar2;
  undefined1 uVar3;
  
  cVar1 = *(char *)(param_1 + 0xcc);
  uVar2 = thunk_FUN_00174bb4(param_1 + 0x58,100);
  if (cVar1 == '\0') {
    if (0x1d < uVar2) {
      if (0x3b < uVar2) {
        uVar3 = 0;
        goto LAB_1080ebb0;
      }
      goto LAB_1080eb94;
    }
  }
  else {
    if (cVar1 != '\x01') {
      if (cVar1 == '\x02') {
        if (0x27 < uVar2) goto LAB_1080ebac;
      }
      else if (0x31 < uVar2) goto LAB_1080eba4;
LAB_1080eb94:
      uVar3 = 1;
      goto LAB_1080ebb0;
    }
    if (0x27 < uVar2) {
LAB_1080ebac:
      uVar3 = 0;
      goto LAB_1080ebb0;
    }
  }
LAB_1080eba4:
  uVar3 = 2;
LAB_1080ebb0:
  *(undefined1 *)(param_1 + 0xcc) = uVar3;
  *(int *)(param_1 + 0xa8) = param_1 + 0xcc;
  *(undefined4 *)(param_1 + 0xac) = 1;
  return 1;
}

