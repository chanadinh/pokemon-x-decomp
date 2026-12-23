/* Unreviewed Ghidra pseudocode from live REA MCP; types require assembly review. */

void FUN_1088070c(undefined4 param_1,int param_2,undefined4 param_3,float param_4)

{
  float local_10;
  
  local_10 = param_4;
  thunk_FUN_003acda4(param_1,&local_10,1);
  if (local_10 < 0.0) {
    local_10 = 50.0;
  }
  *(float *)(param_2 + 0xf8) = local_10;
  return;
}

