/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_1083b030(int *param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  if (DAT_108fcb84 != 0x194a) {
    DAT_108fcb84 = 0x194a;
  }
  iVar1 = (**(code **)(*param_1 + 0xbc))(param_1);
  if (iVar1 == 0) {
    param_1[0x1ae] = 0;
    uVar2 = *(uint *)(&DAT_108d8bf8 + param_2 * 4);
    if (DAT_108fcb84 != 0xfb3) {
      DAT_108fcb84 = 0xfb3;
    }
    FUN_1086fd18((undefined1 *)((int)param_1 + 0x6ca),0xff);
    *(undefined1 *)((int)param_1 + 0x25d) = 0;
    *(undefined1 *)(param_1 + 0x1b2) = 0;
    *(undefined1 *)((int)param_1 + 0x6c9) = 0;
    *(undefined1 *)((int)param_1 + 0x6ca) = 0;
    param_1[0x1b8] = uVar2 & 0xffff;
    param_1[0x1ae] = 0;
    FUN_10859464(param_1,uVar2 & 0xffff);
    return;
  }
  if (param_2 == 0) {
    iVar1 = 200;
  }
  else {
    FUN_108574e8(param_1);
    FUN_1083c68c(param_1,*(uint *)(&DAT_108d8be0 + param_2 * 4) & 0xff);
    iVar1 = 100;
  }
  param_1[0x1ae] = iVar1;
  return;
}

