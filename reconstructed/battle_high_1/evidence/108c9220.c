/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined1 FUN_108c9220(int *param_1)

{
  int iVar1;
  char *pcVar2;
  undefined4 unaff_r4;
  undefined4 in_lr;
  
  iVar1 = (**(code **)(*param_1 + 0x5c))(param_1);
  pcVar2 = *(char **)(param_1[3] + 0x10);
  switch(pcVar2[1]) {
  case '\0':
  case '\x03':
    goto switchD_1086f7d8_caseD_0;
  case '\x01':
    if ((pcVar2[0x49] == '\0') ||
       ((*pcVar2 != '\x03' &&
        ((*(int *)(pcVar2 + (iVar1 + 2U & 3) * 4 + 0x4c) == 0 ||
         (iVar1 = thunk_FUN_004a1c54(), iVar1 == 0)))))) {
      return 2;
    }
switchD_1086f7d8_caseD_0:
    return 1;
  case '\x02':
    return 3;
  case '\x04':
    return *(undefined1 *)(*(int *)(param_1[3] + iVar1 * 4 + 0x828) + 0xbc);
  default:
    FUN_10800394(0,0,0,pcVar2[1],unaff_r4,in_lr);
    return 1;
  }
}

