/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_1086dcc0(int param_1,int param_2)

{
  char cVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  
  cVar1 = *(char *)(param_2 + 0x4a);
  uVar4 = 0;
  *(char *)(param_1 + 0x815) = cVar1;
  do {
    if (*(char *)(param_1 + uVar4 + 0x7ec) == cVar1) goto LAB_1086dcf0;
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 10);
  uVar4 = 10;
LAB_1086dcf0:
  *(char *)(param_1 + 0x816) = (char)uVar4;
  bVar2 = *(byte *)(param_1 + 0x815);
  iVar5 = 2;
  if (bVar2 == 0) {
    iVar3 = 0;
  }
  else if ((bVar2 & 1) == 0) {
    iVar3 = 2;
  }
  else {
    iVar3 = 1;
  }
  if (bVar2 == 1) {
    iVar6 = 0;
  }
  else if ((bVar2 & 1) == 1) {
    iVar6 = 2;
  }
  else {
    iVar6 = 1;
  }
  FUN_1086d014(param_1,0,*(undefined4 *)(param_2 + iVar3 * 4 + 0x4c));
  FUN_1086d014(param_1,1,*(undefined4 *)(param_2 + iVar6 * 4 + 0x4c));
  bVar2 = *(byte *)(param_1 + 0x815);
  if (bVar2 == 2) {
    iVar3 = 0;
  }
  else if ((bVar2 & 1) == 0) {
    iVar3 = 2;
  }
  else {
    iVar3 = 3;
  }
  if (bVar2 == 3) {
    iVar5 = 0;
  }
  else if ((bVar2 & 1) != 1) {
    iVar5 = 3;
  }
  if (*(int *)(param_2 + iVar3 * 4 + 0x4c) != 0) {
    FUN_1086d014(param_1,2);
  }
  if (*(int *)(param_2 + iVar5 * 4 + 0x4c) == 0) {
    return;
  }
  FUN_1086d014(param_1,3);
  return;
}

