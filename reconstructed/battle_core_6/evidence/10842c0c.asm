10842c0c  10402de9  stmdb sp!,{r4,lr}
10842c10  002090e5  ldr r2, [r0,#0x0]
10842c14  802092e5  ldr r2, [r2,#0x80]
10842c18  32ff2fe1  blx r2
10842c1c  a00050e3  cmp r0, #0xa0
10842c20  a1005013  cmpne r0, #0xa1
10842c24  0100a003  moveq r0, #0x1
10842c28  0000a013  movne r0, #0x0
10842c2c  1080bde8  ldmia sp!,{r4,pc}
