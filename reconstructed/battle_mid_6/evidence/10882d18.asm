10882d18  f0402de9  stmdb sp!,{r4,r5,r6,r7,lr}
10882d1c  0cd04de2  sub sp, sp, #0xc
10882d20  0140a0e1  cpy r4, r1
10882d24  0c5092e5  ldr r5, [r2,#0xc]
10882d28  0060a0e1  cpy r6, r0
10882d2c  0120a0e3  mov r2, #0x1
10882d30  04108de2  add r1, sp, #0x4
10882d34  f2f5fdeb  bl 0x10800504
10882d38  0120a0e3  mov r2, #0x1
10882d3c  08108de2  add r1, sp, #0x8
10882d40  0600a0e1  cpy r0, r6
10882d44  eef5fdeb  bl 0x10800504
10882d48  a00194e5  ldr r0, [r4,#0x1a0]
10882d4c  04209de5  ldr r2, [sp,#0x4]
10882d50  0030a0e3  mov r3, #0x0
10882d54  2210a0e3  mov r1, #0x22
10882d58  4e47ffeb  bl 0x10854a98
10882d5c  0070b0e1  movs r7, r0
10882d60  0300001a  bne 0x10882d74
10882d64  0020a0e3  mov r2, #0x0
10882d68  0210a0e1  cpy r1, r2
10882d6c  0200a0e1  cpy r0, r2
10882d70  8bf5fdeb  bl 0x108003a4
10882d74  056184e0  add r6, r4, r5, lsl #0x2
10882d78  0040a0e3  mov r4, #0x0
10882d7c  245396e5  ldr r5, [r6,#0x324]
10882d80  000055e3  cmp r5, #0x0
10882d84  0c0000da  ble 0x10882dbc
10882d88  4c0396e5  ldr r0, [r6,#0x34c]
10882d8c  08109de5  ldr r1, [sp,#0x8]
10882d90  0030a0e3  mov r3, #0x0
10882d94  0220a0e3  mov r2, #0x2
10882d98  000051e3  cmp r1, #0x0
10882d9c  040190e7  ldr r0, [r0,r4,lsl #0x2]
10882da0  0110a013  movne r1, #0x1
10882da4  00108de5  str r1, [sp,#0x0]
10882da8  0710a0e1  cpy r1, r7
10882dac  1272ffeb  bl 0x1085f5fc
10882db0  014084e2  add r4, r4, #0x1
10882db4  050054e1  cmp r4, r5
10882db8  f2ffffba  blt 0x10882d88
10882dbc  0cd08de2  add sp, sp, #0xc
10882dc0  f080bde8  ldmia sp!,{r4,r5,r6,r7,pc}
