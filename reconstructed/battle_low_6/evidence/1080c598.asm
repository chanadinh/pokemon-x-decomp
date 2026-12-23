1080c598  70402de9  stmdb sp!,{r4,r5,r6,lr}
1080c59c  0250a0e1  cpy r5, r2
1080c5a0  001092e5  ldr r1, [r2,#0x0]
1080c5a4  086090e5  ldr r6, [r0,#0x8]
1080c5a8  ff4001e2  and r4, r1, #0xff
1080c5ac  180054e3  cmp r4, #0x18
1080c5b0  0300003a  bcc 0x1080c5c4
1080c5b4  0020a0e3  mov r2, #0x0
1080c5b8  0210a0e1  cpy r1, r2
1080c5bc  0200a0e1  cpy r0, r2
1080c5c0  73cfffeb  bl 0x10800394
1080c5c4  044186e0  add r4, r6, r4, lsl #0x2
1080c5c8  840094e5  ldr r0, [r4,#0x84]
1080c5cc  000050e3  cmp r0, #0x0
1080c5d0  0300001a  bne 0x1080c5e4
1080c5d4  0020a0e3  mov r2, #0x0
1080c5d8  0210a0e1  cpy r1, r2
1080c5dc  0200a0e1  cpy r0, r2
1080c5e0  6bcfffeb  bl 0x10800394
1080c5e4  841094e5  ldr r1, [r4,#0x84]
1080c5e8  040095e5  ldr r0, [r5,#0x4]
1080c5ec  0130a0e3  mov r3, #0x1
1080c5f0  012c81e2  add r2, r1, #0x100
1080c5f4  ff0000e2  and r0, r0, #0xff
1080c5f8  662082e2  add r2, r2, #0x66
1080c5fc  a011a0e1  mov r1, r0, lsr #0x3
1080c600  070000e2  and r0, r0, #0x7
1080c604  01c0d2e7  ldrb r12, [r2,r1]
1080c608  13008ce1  orr r0, r12, r3, lsl r0
1080c60c  0100c2e7  strb r0, [r2,r1]
1080c610  0300a0e1  cpy r0, r3
1080c614  7080bde8  ldmia sp!,{r4,r5,r6,pc}
