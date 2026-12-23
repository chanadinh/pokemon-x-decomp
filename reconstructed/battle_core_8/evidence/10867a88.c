/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_10867a88(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  uint *puVar3;
  uint uVar4;
  uint uVar5;
  uint *puVar6;
  
  uVar1 = FUN_108544a0();
  iVar2 = FUN_108722e8(uVar1,param_3,param_4);
  if (iVar2 != 0) {
    puVar3 = (uint *)FUN_10869f7c(param_1,0xd,param_2);
    *(undefined1 *)((int)puVar3 + 0x16) = 1;
    *(char *)(puVar3 + 3) = (char)param_2;
    *(char *)((int)puVar3 + 0x17) = (char)param_4;
    *(byte *)(puVar3 + 6) = (byte)puVar3[6] | 2;
    *puVar3 = *puVar3 | 0x800000;
    *(char *)(puVar3 + 1) = (char)param_3;
    FUN_10867b48(param_1);
    return;
  }
  puVar3 = (uint *)FUN_10869f7c(param_1,3,param_2);
  FUN_1084d2d4(puVar3 + 1,2,0xd2);
  FUN_1084d29c(puVar3 + 1,param_2);
  *puVar3 = *puVar3 | 0x800000;
  FUN_10819600();
  puVar6 = (uint *)(param_1 + 0x437c);
  uVar4 = *puVar3;
  uVar5 = *puVar6;
  if (((uVar4 & 0x7fffff) >> 0xd <= (uVar5 & 0x7ffff) >> 10) &&
     ((int)puVar3 + ((uVar4 & 0x7fffff) >> 0xd) + (-4 - (int)puVar6) == (uVar5 & 0x7ffff) >> 10)) {
    *puVar6 = (uVar5 >> 0x13 | uVar5 << 0xd) + (uVar4 >> 0xd) * -0x800000 >> 0xd |
              (uVar5 >> 0x13) * 0x80000;
    return;
  }
  FUN_10800394(0,0);
  return;
}

