1080e9a0  70402de9  stmdb sp!,{r4,r5,r6,lr}
1080e9a4  0240a0e1  cpy r4, r2
1080e9a8  001092e5  ldr r1, [r2,#0x0]
1080e9ac  086090e5  ldr r6, [r0,#0x8]
1080e9b0  ff5001e2  and r5, r1, #0xff
1080e9b4  180055e3  cmp r5, #0x18
1080e9b8  0300003a  bcc 0x1080e9cc
1080e9bc  0020a0e3  mov r2, #0x0
1080e9c0  0210a0e1  cpy r1, r2
1080e9c4  0200a0e1  cpy r0, r2
1080e9c8  71c6ffeb  bl 0x10800394
1080e9cc  055186e0  add r5, r6, r5, lsl #0x2
1080e9d0  840095e5  ldr r0, [r5,#0x84]
1080e9d4  000050e3  cmp r0, #0x0
1080e9d8  0300001a  bne 0x1080e9ec
1080e9dc  0020a0e3  mov r2, #0x0
1080e9e0  0210a0e1  cpy r1, r2
1080e9e4  0200a0e1  cpy r0, r2
1080e9e8  69c6ffeb  bl 0x10800394
1080e9ec  845095e5  ldr r5, [r5,#0x84]
1080e9f0  d400c4e1  ldrd r0, r1, [r4,#0x4]
1080e9f4  ff4000e2  and r4, r0, #0xff
1080e9f8  050054e3  cmp r4, #0x5
1080e9fc  ff6001e2  and r6, r1, #0xff
1080ea00  0300003a  bcc 0x1080ea14
1080ea04  0020a0e3  mov r2, #0x0
1080ea08  0210a0e1  cpy r1, r2
1080ea0c  0200a0e1  cpy r0, r2
1080ea10  5fc6ffeb  bl 0x10800394
1080ea14  040085e0  add r0, r5, r4
1080ea18  6d61c0e5  strb r6, [r0,#0x16d]
1080ea1c  0100a0e3  mov r0, #0x1
1080ea20  7080bde8  ldmia sp!,{r4,r5,r6,pc}
