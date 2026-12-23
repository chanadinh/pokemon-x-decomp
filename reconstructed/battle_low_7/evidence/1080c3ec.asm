1080c3ec  70402de9  stmdb sp!,{r4,r5,r6,lr}
1080c3f0  001092e5  ldr r1, [r2,#0x0]
1080c3f4  085090e5  ldr r5, [r0,#0x8]
1080c3f8  ff4001e2  and r4, r1, #0xff
1080c3fc  180054e3  cmp r4, #0x18
1080c400  0300003a  bcc 0x1080c414
1080c404  0020a0e3  mov r2, #0x0
1080c408  0210a0e1  cpy r1, r2
1080c40c  0200a0e1  cpy r0, r2
1080c410  dfcfffeb  bl 0x10800394
1080c414  044185e0  add r4, r5, r4, lsl #0x2
1080c418  840094e5  ldr r0, [r4,#0x84]
1080c41c  000050e3  cmp r0, #0x0
1080c420  0300001a  bne 0x1080c434
1080c424  0020a0e3  mov r2, #0x0
1080c428  0210a0e1  cpy r1, r2
1080c42c  0200a0e1  cpy r0, r2
1080c430  d7cfffeb  bl 0x10800394
1080c434  840094e5  ldr r0, [r4,#0x84]
1080c438  0610a0e3  mov r1, #0x6
1080c43c  410f80e2  add r0, r0, #0x104
1080c440  d020d0e1  ldrsb r2, [r0,#0x0]
1080c444  060052e3  cmp r2, #0x6
1080c448  0010c0b5  strblt r1, [r0,#0x0]
1080c44c  d120d0e1  ldrsb r2, [r0,#0x1]
1080c450  060052e3  cmp r2, #0x6
1080c454  0110c0b5  strblt r1, [r0,#0x1]
1080c458  d220d0e1  ldrsb r2, [r0,#0x2]
1080c45c  060052e3  cmp r2, #0x6
1080c460  0210c0b5  strblt r1, [r0,#0x2]
1080c464  d320d0e1  ldrsb r2, [r0,#0x3]
1080c468  060052e3  cmp r2, #0x6
1080c46c  0310c0b5  strblt r1, [r0,#0x3]
1080c470  d420d0e1  ldrsb r2, [r0,#0x4]
1080c474  060052e3  cmp r2, #0x6
1080c478  0410c0b5  strblt r1, [r0,#0x4]
1080c47c  d520d0e1  ldrsb r2, [r0,#0x5]
1080c480  060052e3  cmp r2, #0x6
1080c484  0510c0b5  strblt r1, [r0,#0x5]
1080c488  d620d0e1  ldrsb r2, [r0,#0x6]
1080c48c  060052e3  cmp r2, #0x6
1080c490  0610c0b5  strblt r1, [r0,#0x6]
1080c494  0100a0e3  mov r0, #0x1
1080c498  7080bde8  ldmia sp!,{r4,r5,r6,pc}
