/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

uint FUN_1086de1c(undefined4 param_1,uint param_2,uint param_3)

{
  switch(param_1) {
  case 0:
    goto joined_r0x1086de70;
  case 1:
    if (param_3 < 2) goto switchD_1086de2c_caseD_4;
    break;
  case 2:
    if (param_3 < 3) goto switchD_1086de2c_caseD_4;
    break;
  case 3:
joined_r0x1086de70:
    if (param_3 == 0) goto switchD_1086de2c_caseD_4;
    break;
  case 4:
    goto switchD_1086de2c_caseD_4;
  }
  FUN_10800394(0,0);
switchD_1086de2c_caseD_4:
  if ((param_2 & 1) == 0) {
    param_3 = param_3 * 2 + 1;
  }
  else {
    param_3 = param_3 << 1;
  }
  return param_3 & 0xff;
}

