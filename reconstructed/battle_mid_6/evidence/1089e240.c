/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_1089e240(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  int iVar2;
  int *piVar3;
  undefined4 local_10;
  
  local_10 = param_4;
  thunk_FUN_003acdc8(param_1,&local_10,1);
  iVar2 = FUN_10855c34(param_2,local_10,0);
  piVar3 = *(int **)(param_2 + iVar2 * 4 + 0x100);
  if ((piVar3 != (int *)0x0) && (iVar2 = (**(code **)(*piVar3 + 0x98))(piVar3), iVar2 != 0)) {
    iVar2 = (**(code **)(*(int *)piVar3[0x1a] + 0x20))((int *)piVar3[0x1a],piVar3[0x1b] & 0xff);
    if ((short)piVar3[0x4e] == 0x2a9) {
      bVar1 = *(byte *)(iVar2 + 0x153);
      if (*(ushort *)((int)piVar3 + 0x13a) != (ushort)bVar1) {
        *(ushort *)((int)piVar3 + 0x13a) = (ushort)bVar1;
        thunk_FUN_004464ec(piVar3[0x4b],(ushort)bVar1);
      }
    }
  }
  return;
}

