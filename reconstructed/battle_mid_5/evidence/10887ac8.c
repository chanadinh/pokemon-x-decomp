/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10887ac8(undefined4 param_1,int param_2,undefined4 param_3,uint param_4)

{
  uint in_fpscr;
  float fVar1;
  uint local_10;
  
  local_10 = param_4;
  thunk_FUN_003acdc8(param_1,&local_10,1);
  fVar1 = (float)VectorUnsignedToFloat(local_10 & 0xffff,(byte)(in_fpscr >> 0x16) & 3);
  *(float *)(*(int *)(param_2 + 0x2ac) + 0x1f0) = fVar1 * 0.017453292;
  return;
}

