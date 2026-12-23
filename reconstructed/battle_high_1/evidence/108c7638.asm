108c7638  10402de9  stmdb sp!,{r4,lr}
108c763c  0040a0e1  cpy r4, r0
108c7640  000090e5  ldr r0, [r0,#0x0]
108c7644  5c1090e5  ldr r1, [r0,#0x5c]
108c7648  0400a0e1  cpy r0, r4
108c764c  31ff2fe1  blx r1
108c7650  0c2094e5  ldr r2, [r4,#0xc]
108c7654  0010a0e1  cpy r1, r0
108c7658  1040bde8  ldmia sp!,{r4,lr}
108c765c  0200a0e1  cpy r0, r2
108c7660  0000a0e1  cpy r0, r0
108c7664  040051e3  cmp r1, #0x4
108c7668  10402de9  stmdb sp!,{r4,lr}
108c766c  0400002a  bcs 0x108c7684
108c7670  010080e0  add r0, r0, r1
108c7674  8400d0e5  ldrb r0, [r0,#0x84]
108c7678  000050e3  cmp r0, #0x0
108c767c  0100a013  movne r0, #0x1
108c7680  1080bde8  ldmia sp!,{r4,pc}
108c7684  0020a0e3  mov r2, #0x0
108c7688  0210a0e1  cpy r1, r2
108c768c  0200a0e1  cpy r0, r2
108c7690  3fe3fceb  bl 0x10800394
108c7694  0100a0e3  mov r0, #0x1
108c7698  1080bde8  ldmia sp!,{r4,pc}
