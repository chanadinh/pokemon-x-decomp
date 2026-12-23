1080da6c  70402de9  stmdb sp!,{r4,r5,r6,lr}
1080da70  0250a0e1  cpy r5, r2
1080da74  001092e5  ldr r1, [r2,#0x0]
1080da78  086090e5  ldr r6, [r0,#0x8]
1080da7c  ff4001e2  and r4, r1, #0xff
1080da80  180054e3  cmp r4, #0x18
1080da84  0300003a  bcc 0x1080da98
1080da88  0020a0e3  mov r2, #0x0
1080da8c  0210a0e1  cpy r1, r2
1080da90  0200a0e1  cpy r0, r2
1080da94  3ecaffeb  bl 0x10800394
1080da98  044186e0  add r4, r6, r4, lsl #0x2
1080da9c  840094e5  ldr r0, [r4,#0x84]
1080daa0  000050e3  cmp r0, #0x0
1080daa4  0300001a  bne 0x1080dab8
1080daa8  0020a0e3  mov r2, #0x0
1080daac  0210a0e1  cpy r1, r2
1080dab0  0200a0e1  cpy r0, r2
1080dab4  36caffeb  bl 0x10800394
1080dab8  841094e5  ldr r1, [r4,#0x84]
1080dabc  040095e5  ldr r0, [r5,#0x4]
1080dac0  0130a0e3  mov r3, #0x1
1080dac4  012c81e2  add r2, r1, #0x100
1080dac8  ff0000e2  and r0, r0, #0xff
1080dacc  662082e2  add r2, r2, #0x66
1080dad0  a011a0e1  mov r1, r0, lsr #0x3
1080dad4  070000e2  and r0, r0, #0x7
1080dad8  01c0d2e7  ldrb r12, [r2,r1]
1080dadc  1300cce1  bic r0, r12, r3, lsl r0
1080dae0  0100c2e7  strb r0, [r2,r1]
1080dae4  0300a0e1  cpy r0, r3
1080dae8  7080bde8  ldmia sp!,{r4,r5,r6,pc}
