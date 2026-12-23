108c825c  10402de9  stmdb sp!,{r4,lr}
108c8260  0040a0e1  cpy r4, r0
108c8264  000090e5  ldr r0, [r0,#0x0]
108c8268  5c1090e5  ldr r1, [r0,#0x5c]
108c826c  0400a0e1  cpy r0, r4
108c8270  31ff2fe1  blx r1
108c8274  0c2094e5  ldr r2, [r4,#0xc]
108c8278  0010a0e1  cpy r1, r0
108c827c  1040bde8  ldmia sp!,{r4,lr}
108c8280  0200a0e1  cpy r0, r2
108c8284  0000a0e1  cpy r0, r0
