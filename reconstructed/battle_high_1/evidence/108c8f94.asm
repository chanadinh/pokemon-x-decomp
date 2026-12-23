108c8f94  10402de9  stmdb sp!,{r4,lr}
108c8f98  001090e5  ldr r1, [r0,#0x0]
108c8f9c  601091e5  ldr r1, [r1,#0x60]
108c8fa0  31ff2fe1  blx r1
108c8fa4  040050e3  cmp r0, #0x4
108c8fa8  0100a013  movne r0, #0x1
108c8fac  0000a003  moveq r0, #0x0
108c8fb0  1080bde8  ldmia sp!,{r4,pc}
