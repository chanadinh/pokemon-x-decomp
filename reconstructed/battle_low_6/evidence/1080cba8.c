/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_1080cba8(int param_1,undefined4 param_2,uint *param_3)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = *(int *)(param_1 + 0x40);
  uVar1 = *param_3 & 0xff;
  if (uVar1 < 0xb) {
    iVar2 = iVar3 + uVar1 * 4;
    if (*(int *)(iVar2 + 0x274) != 0) {
      if (*(int *)(iVar2 + 0xc) != 0) {
        FUN_1084d1c8();
        *(undefined4 *)(iVar2 + 0xc) = 0;
      }
      FUN_1086fd30(iVar3,uVar1);
    }
  }
  else {
    FUN_10800394(0,0);
    FUN_10800394(0,0);
  }
  return 1;
}

