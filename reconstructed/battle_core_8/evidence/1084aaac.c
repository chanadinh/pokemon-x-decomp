/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_1084aaac(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined2 uVar1;
  undefined4 uVar2;
  int iVar3;
  uint *puVar4;
  
  uVar2 = FUN_108544a0();
  iVar3 = FUN_1084d318();
  if (iVar3 == 0) {
    puVar4 = (uint *)FUN_10869f7c(param_1,4,param_2);
    *(char *)((int)puVar4 + 6) = (char)param_2;
    uVar1 = FUN_1084d2f4(uVar2,param_3);
    *(undefined2 *)(puVar4 + 1) = uVar1;
    *puVar4 = *puVar4 | 0x800000;
    FUN_1084d2d4(puVar4 + 2,2,0x183);
    FUN_1084d29c(puVar4 + 2,param_2);
    FUN_10867b48(param_1,puVar4);
  }
  else {
    puVar4 = (uint *)FUN_10869f7c(param_1,3,param_2);
    FUN_1084d2d4(puVar4 + 1,2,0xd2);
    FUN_1084d29c(puVar4 + 1,param_2);
    *puVar4 = *puVar4 | 0x800000;
    FUN_10867b48(param_1,puVar4);
  }
  FUN_108658d4(0x53,1);
  return;
}

