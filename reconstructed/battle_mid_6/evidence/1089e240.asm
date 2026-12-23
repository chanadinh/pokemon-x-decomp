1089e240  38402de9  stmdb sp!,{r3,r4,r5,lr}
1089e244  0140a0e1  cpy r4, r1
1089e248  0120a0e3  mov r2, #0x1
1089e24c  0d10a0e1  cpy r1, sp
1089e250  ab88fdeb  bl 0x10800504
1089e254  00109de5  ldr r1, [sp,#0x0]
1089e258  0020a0e3  mov r2, #0x0
1089e25c  0400a0e1  cpy r0, r4
1089e260  73defeeb  bl 0x10855c34
1089e264  000184e0  add r0, r4, r0, lsl #0x2
1089e268  004190e5  ldr r4, [r0,#0x100]
1089e26c  000054e3  cmp r4, #0x0
1089e270  1800000a  beq 0x1089e2d8
1089e274  000094e5  ldr r0, [r4,#0x0]
1089e278  981090e5  ldr r1, [r0,#0x98]
1089e27c  0400a0e1  cpy r0, r4
1089e280  31ff2fe1  blx r1
1089e284  000050e3  cmp r0, #0x0
1089e288  1200000a  beq 0x1089e2d8
1089e28c  d806c4e1  ldrd r0, r1, [r4,#0x68]
1089e290  ff1001e2  and r1, r1, #0xff
1089e294  002090e5  ldr r2, [r0,#0x0]
1089e298  202092e5  ldr r2, [r2,#0x20]
1089e29c  32ff2fe1  blx r2
1089e2a0  0010a0e1  cpy r1, r0
1089e2a4  010c84e2  add r0, r4, #0x100
1089e2a8  b833d0e1  ldrh r3, [r0,#0x38]
1089e2ac  022c43e2  sub r2, r3, #0x200
1089e2b0  a92052e2  subs r2, r2, #0xa9
1089e2b4  0700001a  bne 0x1089e2d8
1089e2b8  5311d1e5  ldrb r1, [r1,#0x153]
1089e2bc  ba23d0e1  ldrh r2, [r0,#0x3a]
1089e2c0  010052e1  cmp r2, r1
1089e2c4  0300000a  beq 0x1089e2d8
1089e2c8  ba13c0e1  strh r1, [r0,#0x3a]
1089e2cc  2c0194e5  ldr r0, [r4,#0x12c]
1089e2d0  ff1001e2  and r1, r1, #0xff
1089e2d4  b68bfdeb  bl 0x108011b4
1089e2d8  3880bde8  ldmia sp!,{r3,r4,r5,pc}
