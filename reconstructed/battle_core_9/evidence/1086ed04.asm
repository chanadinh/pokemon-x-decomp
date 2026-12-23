1086ed04  f0412de9  stmdb sp!,{r4,r5,r6,r7,r8,lr}
1086ed08  0040a0e3  mov r4, #0x0
1086ed0c  0060a0e1  cpy r6, r0
1086ed10  0480a0e1  cpy r8, r4
1086ed14  840084e0  add r0, r4, r4, lsl #0x1
1086ed18  000186e0  add r0, r6, r0, lsl #0x2
1086ed1c  2710d0e5  ldrb r1, [r0,#0x27]
1086ed20  ff0051e3  cmp r1, #0xff
1086ed24  1000000a  beq 0x1086ed6c
1086ed28  1c5090e5  ldr r5, [r0,#0x1c]
1086ed2c  177c85e2  add r7, r5, #0x1700
1086ed30  827087e2  add r7, r7, #0x82
1086ed34  0000d7e5  ldrb r0, [r7,#0x0]
1086ed38  000050e3  cmp r0, #0x0
1086ed3c  04005013  cmpne r0, #0x4
1086ed40  0300000a  beq 0x1086ed54
1086ed44  0020a0e3  mov r2, #0x0
1086ed48  0210a0e1  cpy r1, r2
1086ed4c  0200a0e1  cpy r0, r2
1086ed50  8f45feeb  bl 0x10800394
1086ed54  175c85e2  add r5, r5, #0x1700
1086ed58  835085e2  add r5, r5, #0x83
1086ed5c  0080c7e5  strb r8, [r7,#0x0]
1086ed60  0000d5e5  ldrb r0, [r5,#0x0]
1086ed64  f00010e3  tst r0, #0xf0
1086ed68  a200001b  blne 0x1086eff8
1086ed6c  014084e2  add r4, r4, #0x1
1086ed70  040054e3  cmp r4, #0x4
1086ed74  e6ffff3a  bcc 0x1086ed14
1086ed78  f081bde8  ldmia sp!,{r4,r5,r6,r7,r8,pc}
