1080c49c  70402de9  stmdb sp!,{r4,r5,r6,lr}
1080c4a0  0250a0e1  cpy r5, r2
1080c4a4  001092e5  ldr r1, [r2,#0x0]
1080c4a8  086090e5  ldr r6, [r0,#0x8]
1080c4ac  ff4001e2  and r4, r1, #0xff
1080c4b0  180054e3  cmp r4, #0x18
1080c4b4  0300003a  bcc 0x1080c4c8
1080c4b8  0020a0e3  mov r2, #0x0
1080c4bc  0210a0e1  cpy r1, r2
1080c4c0  0200a0e1  cpy r0, r2
1080c4c4  b2cfffeb  bl 0x10800394
1080c4c8  044186e0  add r4, r6, r4, lsl #0x2
1080c4cc  840094e5  ldr r0, [r4,#0x84]
1080c4d0  000050e3  cmp r0, #0x0
1080c4d4  0300001a  bne 0x1080c4e8
1080c4d8  0020a0e3  mov r2, #0x0
1080c4dc  0210a0e1  cpy r1, r2
1080c4e0  0200a0e1  cpy r0, r2
1080c4e4  aacfffeb  bl 0x10800394
1080c4e8  841094e5  ldr r1, [r4,#0x84]
1080c4ec  040095e5  ldr r0, [r5,#0x4]
1080c4f0  0130a0e3  mov r3, #0x1
1080c4f4  012c81e2  add r2, r1, #0x100
1080c4f8  ff0000e2  and r0, r0, #0xff
1080c4fc  692082e2  add r2, r2, #0x69
1080c500  a011a0e1  mov r1, r0, lsr #0x3
1080c504  070000e2  and r0, r0, #0x7
1080c508  01c0d2e7  ldrb r12, [r2,r1]
1080c50c  13008ce1  orr r0, r12, r3, lsl r0
1080c510  0100c2e7  strb r0, [r2,r1]
1080c514  0300a0e1  cpy r0, r3
1080c518  7080bde8  ldmia sp!,{r4,r5,r6,pc}
