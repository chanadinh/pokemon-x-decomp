10807e78  10402de9  stmdb sp!,{r4,lr}
10807e7c  0040a0e1  cpy r4, r0
10807e80  c80090e5  ldr r0, [r0,#0xc8]
10807e84  000050e3  cmp r0, #0x0
10807e88  1700000a  beq 0x10807eec
10807e8c  0400a0e1  cpy r0, r4
10807e90  a8fcffeb  bl 0x10807138
10807e94  0010b0e1  movs r1, r0
10807e98  1100000a  beq 0x10807ee4
10807e9c  9000d4e5  ldrb r0, [r4,#0x90]
10807ea0  1c2094e5  ldr r2, [r4,#0x1c]
10807ea4  000182e0  add r0, r2, r0, lsl #0x2
10807ea8  002092e5  ldr r2, [r2,#0x0]
10807eac  0830b0e5  ldr r3, [r0,#0x8]!
10807eb0  0320d2e7  ldrb r2, [r2,r3]
10807eb4  82cca0e1  mov r12, r2, lsl #0x19
10807eb8  a223a0e1  mov r2, r2, lsr #0x7
10807ebc  accea0e1  mov r12, r12, lsr #0x1d
10807ec0  02005ce3  cmp r12, #0x2
10807ec4  0600001a  bne 0x10807ee4
10807ec8  013083e2  add r3, r3, #0x1
10807ecc  ff0012e3  tst r2, #0xff
10807ed0  003080e5  str r3, [r0,#0x0]
10807ed4  0200000a  beq 0x10807ee4
10807ed8  2220d4e5  ldrb r2, [r4,#0x22]
10807edc  082082e3  orr r2, r2, #0x8
10807ee0  2220c4e5  strb r2, [r4,#0x22]
10807ee4  0100a0e1  cpy r0, r1
10807ee8  1080bde8  ldmia sp!,{r4,pc}
10807eec  9000d4e5  ldrb r0, [r4,#0x90]
10807ef0  1c1094e5  ldr r1, [r4,#0x1c]
10807ef4  000181e0  add r0, r1, r0, lsl #0x2
10807ef8  002091e5  ldr r2, [r1,#0x0]
10807efc  0810b0e5  ldr r1, [r0,#0x8]!
10807f00  0120d2e7  ldrb r2, [r2,r1]
10807f04  822ca0e1  mov r2, r2, lsl #0x19
10807f08  a22ea0e1  mov r2, r2, lsr #0x1d
10807f0c  020052e3  cmp r2, #0x2
10807f10  01108102  addeq r1, r1, #0x1
10807f14  00108005  streq r1, [r0,#0x0]
10807f18  0100a0e3  mov r0, #0x1
10807f1c  1080bde8  ldmia sp!,{r4,pc}
