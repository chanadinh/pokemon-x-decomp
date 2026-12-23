1080b088  70402de9  stmdb sp!,{r4,r5,r6,lr}
1080b08c  0250a0e1  cpy r5, r2
1080b090  001092e5  ldr r1, [r2,#0x0]
1080b094  086090e5  ldr r6, [r0,#0x8]
1080b098  ff4001e2  and r4, r1, #0xff
1080b09c  180054e3  cmp r4, #0x18
1080b0a0  0300003a  bcc 0x1080b0b4
1080b0a4  0020a0e3  mov r2, #0x0
1080b0a8  0210a0e1  cpy r1, r2
1080b0ac  0200a0e1  cpy r0, r2
1080b0b0  b7d4ffeb  bl 0x10800394
1080b0b4  044186e0  add r4, r6, r4, lsl #0x2
1080b0b8  840094e5  ldr r0, [r4,#0x84]
1080b0bc  000050e3  cmp r0, #0x0
1080b0c0  0300001a  bne 0x1080b0d4
1080b0c4  0020a0e3  mov r2, #0x0
1080b0c8  0210a0e1  cpy r1, r2
1080b0cc  0200a0e1  cpy r0, r2
1080b0d0  afd4ffeb  bl 0x10800394
1080b0d4  840094e5  ldr r0, [r4,#0x84]
1080b0d8  041095e5  ldr r1, [r5,#0x4]
1080b0dc  0021d0e5  ldrb r2, [r0,#0x100]
1080b0e0  ff1001e2  and r1, r1, #0xff
1080b0e4  010052e1  cmp r2, r1
1080b0e8  0121d015  ldrbne r2, [r0,#0x101]
1080b0ec  01005211  cmpne r2, r1
1080b0f0  0211c015  strbne r1, [r0,#0x102]
1080b0f4  0100a0e3  mov r0, #0x1
1080b0f8  7080bde8  ldmia sp!,{r4,r5,r6,pc}
