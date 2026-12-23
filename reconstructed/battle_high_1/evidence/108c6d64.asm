108c6d64  10402de9  stmdb sp!,{r4,lr}
108c6d68  0040a0e1  cpy r4, r0
108c6d6c  24109fe5  ldr r1, [0x108c6d98]
108c6d70  140090e5  ldr r0, [r0,#0x14]
108c6d74  001084e5  str r1, [r4,#0x0]
108c6d78  000050e3  cmp r0, #0x0
108c6d7c  0200000a  beq 0x108c6d8c
108c6d80  2be5fceb  bl 0x10800234
108c6d84  0000a0e3  mov r0, #0x0
108c6d88  140084e5  str r0, [r4,#0x14]
108c6d8c  0400a0e1  cpy r0, r4
108c6d90  1040bde8  ldmia sp!,{r4,lr}
108c6d94  0ae5fcea  b 0x108001c4
