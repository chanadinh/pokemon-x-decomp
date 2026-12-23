/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10885104(undefined4 param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  uint local_28;
  uint local_24;
  uint auStack_20 [3];
  
  iVar4 = *(int *)(param_3 + 0xc);
  local_3c = 0;
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  local_2c = 0;
  thunk_FUN_003acdc8(param_1,&local_28,1);
  thunk_FUN_003acdc8(param_1,&local_24,1);
  thunk_FUN_003acdc8(param_1,auStack_20,1);
  thunk_FUN_003acf04(param_1,&local_3c,0x10,1);
  piVar3 = *(int **)(param_2 + iVar4 * 4 + 0x414);
  if (piVar3 != (int *)0x0) {
    uVar1 = thunk_FUN_00497bec(*(undefined4 *)(*piVar3 + 0x80),piVar3[1]);
    uVar1 = thunk_FUN_00497b70(uVar1,&local_3c);
    uVar1 = thunk_FUN_004977b0(piVar3[2],uVar1);
    iVar4 = thunk_FUN_0048bcdc();
    uVar2 = *(uint *)(iVar4 + 0x10);
    iVar4 = thunk_FUN_0048bcdc(uVar1);
    *(uint *)(iVar4 + 0x10) =
         local_28 & 0xff | uVar2 & 0xff000000 | (local_24 & 0xff) << 8 |
         (auStack_20[0] & 0xff) << 0x10;
  }
  return;
}

