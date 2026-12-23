/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_1086fff0(undefined4 *param_1,int param_2)

{
  undefined1 uVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
  *(char *)((int)param_1 + 0x153) = (char)param_2;
  uVar4 = *param_1;
  uVar3 = thunk_FUN_0012f9a4(uVar4);
  thunk_FUN_0039c374(uVar4,param_2);
  uVar5 = *param_1;
  uVar1 = thunk_FUN_0039bcf0(uVar5);
  *(undefined1 *)(param_1 + 0x40) = uVar1;
  uVar1 = thunk_FUN_004a1a34(uVar5);
  *(undefined1 *)((int)param_1 + 0x101) = uVar1;
  *(undefined1 *)((int)param_1 + 0x102) = 0x12;
  uVar1 = thunk_FUN_004a0a24(uVar5);
  *(undefined1 *)((int)param_1 + 0x103) = uVar1;
  uVar2 = thunk_FUN_004a16f0(uVar5,1);
  *(undefined2 *)((int)param_1 + 0xf6) = uVar2;
  uVar2 = thunk_FUN_004a16f0(uVar5,2);
  *(undefined2 *)(param_1 + 0x3e) = uVar2;
  uVar2 = thunk_FUN_004a16f0(uVar5,3);
  *(undefined2 *)((int)param_1 + 0xfa) = uVar2;
  uVar2 = thunk_FUN_004a16f0(uVar5,4);
  *(undefined2 *)(param_1 + 0x3f) = uVar2;
  uVar2 = thunk_FUN_004a16f0(uVar5,5);
  *(undefined2 *)((int)param_1 + 0xfe) = uVar2;
  if (*(short *)(param_1 + 3) == 0x1ec && param_2 == 0) {
    *(byte *)((int)param_1 + 0x1b) = *(byte *)((int)param_1 + 0x1b) & 0xe0;
    uVar2 = thunk_FUN_0049feec(uVar4);
    *(undefined2 *)((int)param_1 + 0x14e) = uVar2;
  }
  thunk_FUN_0012f978(uVar4,uVar3);
  return;
}

