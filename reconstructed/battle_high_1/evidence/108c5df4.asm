10801d14  04f01fe5  ldr pc, [0x10801d18]
108c5df4  10402de9  stmdb sp!,{r4,lr}
108c5df8  0040a0e1  cpy r4, r0
108c5dfc  000090e5  ldr r0, [r0,#0x0]
108c5e00  981090e5  ldr r1, [r0,#0x98]
108c5e04  0400a0e1  cpy r0, r4
108c5e08  31ff2fe1  blx r1
108c5e0c  000050e3  cmp r0, #0x0
108c5e10  b0309415  ldrne r3, [r4,#0xb0]
108c5e14  00005313  cmpne r3, #0x0
108c5e18  0500000a  beq 0x108c5e34
108c5e1c  680094e5  ldr r0, [r4,#0x68]
108c5e20  7c10b0e5  ldr r1, [r0,#0x7c]!
108c5e24  742190e5  ldr r2, [r0,#0x174]
108c5e28  1040bde8  ldmia sp!,{r4,lr}
108c5e2c  0300a0e1  cpy r0, r3
108c5e30  b7effcea  b 0x10801d14
108c5e34  1080bde8  ldmia sp!,{r4,pc}
