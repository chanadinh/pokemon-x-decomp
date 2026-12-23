108c5cc8  10402de9  stmdb sp!,{r4,lr}
108c5ccc  0040a0e1  cpy r4, r0
108c5cd0  000090e5  ldr r0, [r0,#0x0]
108c5cd4  981090e5  ldr r1, [r0,#0x98]
108c5cd8  0400a0e1  cpy r0, r4
108c5cdc  31ff2fe1  blx r1
108c5ce0  000050e3  cmp r0, #0x0
108c5ce4  6400d415  ldrbne r0, [r4,#0x64]
108c5ce8  00005013  cmpne r0, #0x0
108c5cec  0500000a  beq 0x108c5d08
108c5cf0  680094e5  ldr r0, [r4,#0x68]
108c5cf4  a41094e5  ldr r1, [r4,#0xa4]
108c5cf8  ec0190e5  ldr r0, [r0,#0x1ec]
108c5cfc  5cebfceb  bl 0x10800a74
108c5d00  0000a0e3  mov r0, #0x0
108c5d04  6400c4e5  strb r0, [r4,#0x64]
108c5d08  1080bde8  ldmia sp!,{r4,pc}
