/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_10874634(int param_1,uint param_2)

{
  int iVar1;
  char *pcVar2;
  
  iVar1 = *(int *)(param_1 + 4);
  pcVar2 = *(char **)(iVar1 + 0x10);
  switch(pcVar2[1]) {
  case '\0':
  case '\x03':
    goto switchD_10874654_caseD_0;
  case '\x01':
    return 2;
  case '\x02':
    return 3;
  case '\x04':
    if (*pcVar2 != '\0') {
      FUN_10800394(0,0);
    }
    if (*(byte *)(iVar1 + 0x815) != param_2) {
      return 5;
    }
switchD_10874654_caseD_0:
    return 1;
  default:
    FUN_10800394(0,0);
    return 1;
  }
}

