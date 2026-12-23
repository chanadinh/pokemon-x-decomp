10808d18  70402de9  stmdb sp!,{r4,r5,r6,lr}
10808d1c  060092e8  ldmia r2,{r1,r2}
10808d20  086090e5  ldr r6, [r0,#0x8]
10808d24  ff4001e2  and r4, r1, #0xff
10808d28  180054e3  cmp r4, #0x18
10808d2c  ff5002e2  and r5, r2, #0xff
10808d30  0300003a  bcc 0x10808d44
10808d34  0020a0e3  mov r2, #0x0
10808d38  0210a0e1  cpy r1, r2
10808d3c  0200a0e1  cpy r0, r2
10808d40  93ddffeb  bl 0x10800394
10808d44  044186e0  add r4, r6, r4, lsl #0x2
10808d48  840094e5  ldr r0, [r4,#0x84]
10808d4c  000050e3  cmp r0, #0x0
10808d50  0300001a  bne 0x10808d64
10808d54  0020a0e3  mov r2, #0x0
10808d58  0210a0e1  cpy r1, r2
10808d5c  0200a0e1  cpy r0, r2
10808d60  8bddffeb  bl 0x10800394
10808d64  841094e5  ldr r1, [r4,#0x84]
10808d68  850165e0  rsb r0, r5, r5, lsl #0x3
10808d6c  800081e0  add r0, r1, r0, lsl #0x1
10808d70  010c80e2  add r0, r0, #0x100
10808d74  160080e2  add r0, r0, #0x16
10808d78  0b20d0e5  ldrb r2, [r0,#0xb]
10808d7c  f00012e3  tst r2, #0xf0
10808d80  0500001a  bne 0x10808d9c
10808d84  f020c2e3  bic r2, r2, #0xf0
10808d88  102082e3  orr r2, r2, #0x10
10808d8c  0b20c0e5  strb r2, [r0,#0xb]
10808d90  5621d1e5  ldrb r2, [r1,#0x156]
10808d94  012082e2  add r2, r2, #0x1
10808d98  5621c1e5  strb r2, [r1,#0x156]
10808d9c  0b10d0e5  ldrb r1, [r0,#0xb]
10808da0  0c20d0e5  ldrb r2, [r0,#0xc]
10808da4  0f10c1e3  bic r1, r1, #0xf
10808da8  011081e3  orr r1, r1, #0x1
10808dac  000052e3  cmp r2, #0x0
10808db0  0b10c0e5  strb r1, [r0,#0xb]
10808db4  0800000a  beq 0x10808ddc
10808db8  0520d0e5  ldrb r2, [r0,#0x5]
10808dbc  ff3001e2  and r3, r1, #0xff
10808dc0  0f1001e2  and r1, r1, #0xf
10808dc4  0f20c2e3  bic r2, r2, #0xf
10808dc8  021081e1  orr r1, r1, r2
10808dcc  0f20c3e3  bic r2, r3, #0xf
10808dd0  f030c1e3  bic r3, r1, #0xf0
10808dd4  021083e1  orr r1, r3, r2
10808dd8  0510c0e5  strb r1, [r0,#0x5]
10808ddc  0100a0e3  mov r0, #0x1
10808de0  7080bde8  ldmia sp!,{r4,r5,r6,pc}
