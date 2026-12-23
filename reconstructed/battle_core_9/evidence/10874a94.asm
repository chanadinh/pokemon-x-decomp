10874a94  f05f2de9  stmdb sp!,{r4,r5,r6,r7,r8,r9,r10,r11,r12,lr}
10874a98  0040a0e1  cpy r4, r0
10874a9c  0380a0e1  cpy r8, r3
10874aa0  0290a0e1  cpy r9, r2
10874aa4  ffb0a0e3  mov r11, #0xff
10874aa8  b0109fe5  ldr r1, [0x10874b60]
10874aac  b0009fe5  ldr r0, [0x10874b64]
10874ab0  6c2091e5  ldr r2, [r1,#0x6c]
10874ab4  000052e1  cmp r2, r0
10874ab8  6c008115  strne r0, [r1,#0x6c]
10874abc  060c84e2  add r0, r4, #0x600
10874ac0  ca0080e2  add r0, r0, #0xca
10874ac4  0b10a0e1  cpy r1, r11
10874ac8  0050a0e1  cpy r5, r0
10874acc  91ecffeb  bl 0x1086fd18
10874ad0  c8b6c4e5  strb r11, [r4,#0x6c8]
10874ad4  00a0a0e3  mov r10, #0x0
10874ad8  c9b6c4e5  strb r11, [r4,#0x6c9]
10874adc  5da2c4e5  strb r10, [r4,#0x25d]
10874ae0  000094e5  ldr r0, [r4,#0x0]
10874ae4  016b84e2  add r6, r4, #0x400
10874ae8  067c84e2  add r7, r4, #0x600
10874aec  b26f86e2  add r6, r6, #0x2c8
10874af0  0c2190e5  ldr r2, [r0,#0x10c]
10874af4  c97087e2  add r7, r7, #0xc9
10874af8  0910a0e1  cpy r1, r9
10874afc  0400a0e1  cpy r0, r4
10874b00  32ff2fe1  blx r2
10874b04  0000c6e5  strb r0, [r6,#0x0]
10874b08  000094e5  ldr r0, [r4,#0x0]
10874b0c  0910a0e1  cpy r1, r9
10874b10  0c2190e5  ldr r2, [r0,#0x10c]
10874b14  0400a0e1  cpy r0, r4
10874b18  32ff2fe1  blx r2
10874b1c  0000c7e5  strb r0, [r7,#0x0]
10874b20  000094e5  ldr r0, [r4,#0x0]
10874b24  0910a0e1  cpy r1, r9
10874b28  0c2190e5  ldr r2, [r0,#0x10c]
10874b2c  0400a0e1  cpy r0, r4
10874b30  32ff2fe1  blx r2
10874b34  0000c5e5  strb r0, [r5,#0x0]
10874b38  4087c4e5  strb r8, [r4,#0x740]
10874b3c  b8a684e5  str r10, [r4,#0x6b8]
10874b40  000094e5  ldr r0, [r4,#0x0]
10874b44  bc1090e5  ldr r1, [r0,#0xbc]
10874b48  0400a0e1  cpy r0, r4
10874b4c  31ff2fe1  blx r1
10874b50  000050e3  cmp r0, #0x0
10874b54  6400a013  movne r0, #0x64
10874b58  b8068415  strne r0, [r4,#0x6b8]
10874b5c  f09fbde8  ldmia sp!,{r4,r5,r6,r7,r8,r9,r10,r11,r12,pc}
