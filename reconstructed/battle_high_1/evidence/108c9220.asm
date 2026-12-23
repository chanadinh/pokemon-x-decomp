1086f7c4  0000a0e1  cpy r0, r0
108c9220  10402de9  stmdb sp!,{r4,lr}
108c9224  0040a0e1  cpy r4, r0
108c9228  000090e5  ldr r0, [r0,#0x0]
108c922c  5c1090e5  ldr r1, [r0,#0x5c]
108c9230  0400a0e1  cpy r0, r4
108c9234  31ff2fe1  blx r1
108c9238  0c2094e5  ldr r2, [r4,#0xc]
108c923c  0010a0e1  cpy r1, r0
108c9240  1040bde8  ldmia sp!,{r4,lr}
108c9244  0200a0e1  cpy r0, r2
108c9248  5d99feea  b 0x1086f7c4
