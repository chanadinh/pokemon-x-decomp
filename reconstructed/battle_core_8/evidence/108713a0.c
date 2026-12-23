/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_108713a0(int param_1)

{
  uint in_fpscr;
  undefined4 uVar1;
  double dVar2;
  double dVar3;
  
  dVar3 = (double)VectorUnsignedToFloat
                            ((uint)*(ushort *)(param_1 + 0xe),(byte)(in_fpscr >> 0x16) & 3);
  dVar2 = (double)VectorUnsignedToFloat
                            ((uint)*(ushort *)(param_1 + 0x10) * 100,(byte)(in_fpscr >> 0x16) & 3);
  dVar2 = dVar2 / dVar3;
  if (0.0 < dVar2) {
    dVar2 = dVar2 * 4096.0 + 0.5;
  }
  else {
    dVar2 = dVar2 * 4096.0 - 0.5;
  }
  uVar1 = VectorFloatToSigned(dVar2,3);
  return uVar1;
}

