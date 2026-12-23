/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

uint switchD_108a0fbc::caseD_5c
               (undefined4 param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  undefined4 unaff_r4;
  
  uVar1 = FUN_1085dc68(param_1,*param_2);
  iVar2 = FUN_1084d3c0(1,uVar1,param_3,param_4,unaff_r4);
  do {
    if (iVar2 == 0) {
      uVar3 = 1;
LAB_108a53c4:
      return uVar3 ^ 1;
    }
    if (*(short *)(iVar2 + 0x38) == 3) {
      uVar3 = 0;
      goto LAB_108a53c4;
    }
    iVar2 = FUN_1084d370(iVar2);
  } while( true );
}

