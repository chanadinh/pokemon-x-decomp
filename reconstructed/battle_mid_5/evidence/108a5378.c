/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

uint FUN_108a5378(uint param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = FUN_1084d3c0(1);
  do {
    if (iVar1 == 0) {
      uVar2 = 1;
LAB_108a53c4:
      return uVar2 ^ 1;
    }
    if (*(ushort *)(iVar1 + 0x38) == param_1) {
      uVar2 = 0;
      goto LAB_108a53c4;
    }
    iVar1 = FUN_1084d370(iVar1);
  } while( true );
}

