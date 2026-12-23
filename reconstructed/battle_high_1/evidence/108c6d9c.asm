108c6d9c  10402de9  stmdb sp!,{r4,lr}
108c6da0  0040a0e1  cpy r4, r0
108c6da4  140090e5  ldr r0, [r0,#0x14]
108c6da8  1c109fe5  ldr r1, [0x108c6dcc]
108c6dac  000050e3  cmp r0, #0x0
108c6db0  001084e5  str r1, [r4,#0x0]
108c6db4  0200000a  beq 0x108c6dc4
108c6db8  1de5fceb  bl 0x10800234
108c6dbc  0000a0e3  mov r0, #0x0
108c6dc0  140084e5  str r0, [r4,#0x14]
108c6dc4  0400a0e1  cpy r0, r4
108c6dc8  1080bde8  ldmia sp!,{r4,pc}
