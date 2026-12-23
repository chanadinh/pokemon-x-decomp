1080d9ec  70402de9  stmdb sp!,{r4,r5,r6,lr}
1080d9f0  0250a0e1  cpy r5, r2
1080d9f4  001092e5  ldr r1, [r2,#0x0]
1080d9f8  086090e5  ldr r6, [r0,#0x8]
1080d9fc  ff4001e2  and r4, r1, #0xff
1080da00  180054e3  cmp r4, #0x18
1080da04  0300003a  bcc 0x1080da18
1080da08  0020a0e3  mov r2, #0x0
1080da0c  0210a0e1  cpy r1, r2
1080da10  0200a0e1  cpy r0, r2
1080da14  5ecaffeb  bl 0x10800394
1080da18  044186e0  add r4, r6, r4, lsl #0x2
1080da1c  840094e5  ldr r0, [r4,#0x84]
1080da20  000050e3  cmp r0, #0x0
1080da24  0300001a  bne 0x1080da38
1080da28  0020a0e3  mov r2, #0x0
1080da2c  0210a0e1  cpy r1, r2
1080da30  0200a0e1  cpy r0, r2
1080da34  56caffeb  bl 0x10800394
1080da38  841094e5  ldr r1, [r4,#0x84]
1080da3c  040095e5  ldr r0, [r5,#0x4]
1080da40  0130a0e3  mov r3, #0x1
1080da44  012c81e2  add r2, r1, #0x100
1080da48  ff0000e2  and r0, r0, #0xff
1080da4c  692082e2  add r2, r2, #0x69
1080da50  a011a0e1  mov r1, r0, lsr #0x3
1080da54  070000e2  and r0, r0, #0x7
1080da58  01c0d2e7  ldrb r12, [r2,r1]
1080da5c  1300cce1  bic r0, r12, r3, lsl r0
1080da60  0100c2e7  strb r0, [r2,r1]
1080da64  0300a0e1  cpy r0, r3
1080da68  7080bde8  ldmia sp!,{r4,r5,r6,pc}
