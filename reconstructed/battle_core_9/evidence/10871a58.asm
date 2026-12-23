10871a58  f0412de9  stmdb sp!,{r4,r5,r6,r7,r8,lr}
10871a5c  0040a0e1  cpy r4, r0
10871a60  0270a0e1  cpy r7, r2
10871a64  98109fe5  ldr r1, [0x10871b04]
10871a68  98009fe5  ldr r0, [0x10871b08]
10871a6c  0350a0e1  cpy r5, r3
10871a70  6c2091e5  ldr r2, [r1,#0x6c]
10871a74  000052e1  cmp r2, r0
10871a78  6c008115  strne r0, [r1,#0x6c]
10871a7c  060c84e2  add r0, r4, #0x600
10871a80  ca0080e2  add r0, r0, #0xca
10871a84  ff10a0e3  mov r1, #0xff
10871a88  0060a0e1  cpy r6, r0
10871a8c  a1f8ffeb  bl 0x1086fd18
10871a90  0020a0e3  mov r2, #0x0
10871a94  5d22c4e5  strb r2, [r4,#0x25d]
10871a98  c876c4e5  strb r7, [r4,#0x6c8]
10871a9c  c956c4e5  strb r5, [r4,#0x6c9]
10871aa0  0050c6e5  strb r5, [r6,#0x0]
10871aa4  b82684e5  str r2, [r4,#0x6b8]
10871aa8  bc2684e5  str r2, [r4,#0x6bc]
10871aac  000094e5  ldr r0, [r4,#0x0]
10871ab0  bc1090e5  ldr r1, [r0,#0xbc]
10871ab4  0400a0e1  cpy r0, r4
10871ab8  31ff2fe1  blx r1
10871abc  000050e3  cmp r0, #0x0
10871ac0  0e00001a  bne 0x10871b00
10871ac4  001094e5  ldr r1, [r4,#0x0]
10871ac8  3c709fe5  ldr r7, [0x10871b0c]
10871acc  0400a0e1  cpy r0, r4
10871ad0  0060a0e3  mov r6, #0x0
10871ad4  c01091e5  ldr r1, [r1,#0xc0]
10871ad8  0050e0e3  mvn r5, #0x0
10871adc  31ff2fe1  blx r1
10871ae0  000050e3  cmp r0, #0x0
10871ae4  0500001a  bne 0x10871b00
10871ae8  0630a0e1  cpy r3, r6
10871aec  0520a0e1  cpy r2, r5
10871af0  0700a0e1  cpy r0, r7
10871af4  f041bde8  ldmia sp!,{r4,r5,r6,r7,r8,lr}
10871af8  0010a0e3  mov r1, #0x0
10871afc  d239feea  b 0x1080024c
10871b00  f081bde8  ldmia sp!,{r4,r5,r6,r7,r8,pc}
