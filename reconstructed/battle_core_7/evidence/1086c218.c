/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

/* WARNING: Removing unreachable block (ram,0x1086c2ac) */
/* WARNING: Removing unreachable block (ram,0x1086c258) */

void FUN_1086c218(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 auStack_8 [2];
  
  uVar1 = *(undefined4 *)(param_1 + 0xc);
  auStack_8[1] = param_3;
  auStack_8[0] = param_2;
  uVar2 = 0;
  puVar3 = auStack_8;
  do {
    (&DAT_10b0f460)[uVar2] = *puVar3;
    uVar2 = uVar2 + 1;
    puVar3 = puVar3 + 1;
  } while (uVar2 < 2);
  FUN_1084dbf4(uVar1,0x35,2,&DAT_10b0f460);
  return;
}

