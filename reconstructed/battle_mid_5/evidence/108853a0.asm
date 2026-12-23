108853a0  f8402de9  stmdb sp!,{r3,r4,r5,r6,r7,lr}
108853a4  0140a0e1  cpy r4, r1
108853a8  0d10a0e1  cpy r1, sp
108853ac  0c5092e5  ldr r5, [r2,#0xc]
108853b0  0120a0e3  mov r2, #0x1
108853b4  52ecfdeb  bl 0x10800504
108853b8  056184e0  add r6, r4, r5, lsl #0x2
108853bc  0040a0e3  mov r4, #0x0
108853c0  245396e5  ldr r5, [r6,#0x324]
108853c4  000055e3  cmp r5, #0x0
108853c8  0a0000da  ble 0x108853f8
108853cc  4c0396e5  ldr r0, [r6,#0x34c]
108853d0  00109de5  ldr r1, [sp,#0x0]
108853d4  040190e7  ldr r0, [r0,r4,lsl #0x2]
108853d8  000051e3  cmp r1, #0x0
108853dc  0110a013  movne r1, #0x1
108853e0  002090e5  ldr r2, [r0,#0x0]
108853e4  a82092e5  ldr r2, [r2,#0xa8]
108853e8  32ff2fe1  blx r2
108853ec  014084e2  add r4, r4, #0x1
108853f0  050054e1  cmp r4, r5
108853f4  f4ffffba  blt 0x108853cc
108853f8  f880bde8  ldmia sp!,{r3,r4,r5,r6,r7,pc}
