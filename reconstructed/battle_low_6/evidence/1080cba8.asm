1080cba8  70402de9  stmdb sp!,{r4,r5,r6,lr}
1080cbac  001092e5  ldr r1, [r2,#0x0]
1080cbb0  406090e5  ldr r6, [r0,#0x40]
1080cbb4  ff4001e2  and r4, r1, #0xff
1080cbb8  0b0054e3  cmp r4, #0xb
1080cbbc  0300003a  bcc 0x1080cbd0
1080cbc0  0020a0e3  mov r2, #0x0
1080cbc4  0210a0e1  cpy r1, r2
1080cbc8  0200a0e1  cpy r0, r2
1080cbcc  f0cdffeb  bl 0x10800394
1080cbd0  0b0054e3  cmp r4, #0xb
1080cbd4  0e00002a  bcs 0x1080cc14
1080cbd8  045186e0  add r5, r6, r4, lsl #0x2
1080cbdc  740295e5  ldr r0, [r5,#0x274]
1080cbe0  000050e3  cmp r0, #0x0
1080cbe4  0800000a  beq 0x1080cc0c
1080cbe8  0c0095e5  ldr r0, [r5,#0xc]
1080cbec  000050e3  cmp r0, #0x0
1080cbf0  0200000a  beq 0x1080cc00
1080cbf4  730101eb  bl 0x1084d1c8
1080cbf8  0000a0e3  mov r0, #0x0
1080cbfc  0c0085e5  str r0, [r5,#0xc]
1080cc00  0410a0e1  cpy r1, r4
1080cc04  0600a0e1  cpy r0, r6
1080cc08  488c01eb  bl 0x1086fd30
1080cc0c  0100a0e3  mov r0, #0x1
1080cc10  7080bde8  ldmia sp!,{r4,r5,r6,pc}
1080cc14  0020a0e3  mov r2, #0x0
1080cc18  0210a0e1  cpy r1, r2
1080cc1c  0200a0e1  cpy r0, r2
1080cc20  dbcdffeb  bl 0x10800394
1080cc24  00f020e3  nop
1080cc28  00f020e3  nop
1080cc2c  f6ffffea  b 0x1080cc0c
