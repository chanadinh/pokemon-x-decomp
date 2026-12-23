108c75e0  10402de9  stmdb sp!,{r4,lr}
108c75e4  0040a0e1  cpy r4, r0
108c75e8  000090e5  ldr r0, [r0,#0x0]
108c75ec  102190e5  ldr r2, [r0,#0x110]
108c75f0  0400a0e1  cpy r0, r4
108c75f4  32ff2fe1  blx r2
108c75f8  010000e2  and r0, r0, #0x1
108c75fc  0010a0e1  cpy r1, r0
108c7600  0c0094e5  ldr r0, [r4,#0xc]
108c7604  1040bde8  ldmia sp!,{r4,lr}
108c7608  0000a0e1  cpy r0, r0
108c760c  1508d0e5  ldrb r0, [r0,#0x815]
108c7610  010000e2  and r0, r0, #0x1
108c7614  010050e1  cmp r0, r1
108c7618  0100a003  moveq r0, #0x1
108c761c  0000a013  movne r0, #0x0
108c7620  1eff2fe1  bx lr
