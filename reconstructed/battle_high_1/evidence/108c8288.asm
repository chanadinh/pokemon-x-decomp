108c8288  10402de9  stmdb sp!,{r4,lr}
108c828c  0040a0e1  cpy r4, r0
108c8290  4c9dfeeb  bl 0x1086f7c8
108c8294  101094e5  ldr r1, [r4,#0x10]
108c8298  0110d1e5  ldrb r1, [r1,#0x1]
108c829c  030051e3  cmp r1, #0x3
108c82a0  02008002  addeq r0, r0, #0x2
108c82a4  ff000002  andeq r0, r0, #0xff
108c82a8  1080bde8  ldmia sp!,{r4,pc}
