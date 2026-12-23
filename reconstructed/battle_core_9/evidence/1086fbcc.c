/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_1086fbcc(int param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  uVar3 = (uint)*(byte *)(param_1 + 0x205);
  iVar4 = param_1 + uVar3;
  uVar1 = (uint)*(byte *)(iVar4 + 0x202);
  if (uVar1 == 6) {
    iVar2 = param_1 + uVar3 * 0x30;
    FUN_108747fc(iVar2 + 0x172);
    FUN_108747fc(iVar2 + 0x17a,iVar2 + 0x182);
    FUN_108747fc(iVar2 + 0x182);
    FUN_108747fc(iVar2 + 0x18a,iVar2 + 0x192);
    FUN_108747fc(iVar2 + 0x192,iVar2 + 0x19a);
    uVar1 = 5;
  }
  FUN_108747fc(param_1 + uVar3 * 0x30 + uVar1 * 8 + 0x172,param_2);
  if (*(byte *)(iVar4 + 0x202) < 6) {
    *(byte *)(iVar4 + 0x202) = *(byte *)(iVar4 + 0x202) + 1;
  }
  return;
}

