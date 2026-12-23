/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_108c9018(int *param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  byte abStack_10 [4];
  byte abStack_c [4];
  
  uVar1 = (**(code **)(*param_1 + 0x110))(param_1);
  puVar2 = (undefined4 *)param_1[5];
  FUN_108704cc(*puVar2,uVar1,abStack_10,abStack_c);
  if ((uint)abStack_c[0] < (uint)*(byte *)(puVar2 + (uint)abStack_10[0] * 7 + 7)) {
    uVar1 = puVar2[(uint)abStack_10[0] * 7 + abStack_c[0] + 1];
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

