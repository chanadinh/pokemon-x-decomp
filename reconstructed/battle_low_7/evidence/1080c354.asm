1080c354  f0412de9  stmdb sp!,{r4,r5,r6,r7,r8,lr}
1080c358  0a0092e8  ldmia r2,{r1,r3}
1080c35c  082092e5  ldr r2, [r2,#0x8]
1080c360  087090e5  ldr r7, [r0,#0x8]
1080c364  ff4001e2  and r4, r1, #0xff
1080c368  180054e3  cmp r4, #0x18
1080c36c  ff5003e2  and r5, r3, #0xff
1080c370  ff6002e2  and r6, r2, #0xff
1080c374  0300003a  bcc 0x1080c388
1080c378  0020a0e3  mov r2, #0x0
1080c37c  0210a0e1  cpy r1, r2
1080c380  0200a0e1  cpy r0, r2
1080c384  02d0ffeb  bl 0x10800394
1080c388  044187e0  add r4, r7, r4, lsl #0x2
1080c38c  840094e5  ldr r0, [r4,#0x84]
1080c390  000050e3  cmp r0, #0x0
1080c394  0300001a  bne 0x1080c3a8
1080c398  0020a0e3  mov r2, #0x0
1080c39c  0210a0e1  cpy r1, r2
1080c3a0  0200a0e1  cpy r0, r2
1080c3a4  facfffeb  bl 0x10800394
1080c3a8  0510a0e1  cpy r1, r5
1080c3ac  840094e5  ldr r0, [r4,#0x84]
1080c3b0  812165e0  rsb r2, r5, r1, lsl #0x3
1080c3b4  823080e0  add r3, r0, r2, lsl #0x1
1080c3b8  2221d3e5  ldrb r2, [r3,#0x122]
1080c3bc  000052e3  cmp r2, #0x0
1080c3c0  0700001a  bne 0x1080c3e4
1080c3c4  1821d3e5  ldrb r2, [r3,#0x118]
1080c3c8  062042e0  sub r2, r2, r6
1080c3cc  000052e3  cmp r2, #0x0
1080c3d0  0020a0b3  movlt r2, #0x0
1080c3d4  ff2002e2  and r2, r2, #0xff
1080c3d8  1821c3e5  strb r2, [r3,#0x118]
1080c3dc  000090e5  ldr r0, [r0,#0x0]
1080c3e0  25d0ffeb  bl 0x1080047c
1080c3e4  0100a0e3  mov r0, #0x1
1080c3e8  f081bde8  ldmia sp!,{r4,r5,r6,r7,r8,pc}
