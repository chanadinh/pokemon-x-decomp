/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

undefined4 FUN_108083c0(undefined4 *param_1,int *param_2,uint *param_3)

{
  undefined4 uVar1;
  int iVar2;
  
  if (*param_2 == 0) {
    uVar1 = FUN_10873164(*param_1,param_1[2],*param_3 & 0xff);
    FUN_1083c518(param_1[0x32],uVar1);
    *param_2 = *param_2 + 1;
  }
  else if ((*param_2 == 1) && (iVar2 = FUN_1083bdd4(param_1[0x32]), iVar2 != 0)) {
    return 1;
  }
  return 0;
}

