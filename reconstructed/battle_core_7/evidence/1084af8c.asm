1084af8c  f8402de9  stmdb sp!,{r3,r4,r5,r6,r7,lr}
1084af90  0040a0e1  cpy r4, r0
1084af94  010a80e2  add r0, r0, #0x1000
1084af98  0150a0e1  cpy r5, r1
1084af9c  830f80e2  add r0, r0, #0x20c
1084afa0  c98400eb  bl 0x1086c2cc
1084afa4  0a0050e3  cmp r0, #0xa
1084afa8  1b00000a  beq 0x1084b01c
1084afac  086094e5  ldr r6, [r4,#0x8]
1084afb0  180055e3  cmp r5, #0x18
1084afb4  0300003a  bcc 0x1084afc8
1084afb8  0020a0e3  mov r2, #0x0
1084afbc  0210a0e1  cpy r1, r2
1084afc0  0200a0e1  cpy r0, r2
1084afc4  f2d4feeb  bl 0x10800394
1084afc8  056186e0  add r6, r6, r5, lsl #0x2
1084afcc  840096e5  ldr r0, [r6,#0x84]
1084afd0  000050e3  cmp r0, #0x0
1084afd4  0300001a  bne 0x1084afe8
1084afd8  0020a0e3  mov r2, #0x0
1084afdc  0210a0e1  cpy r1, r2
1084afe0  0200a0e1  cpy r0, r2
1084afe4  ead4feeb  bl 0x10800394
1084afe8  846096e5  ldr r6, [r6,#0x84]
1084afec  0c0094e5  ldr r0, [r4,#0xc]
1084aff0  0030a0e3  mov r3, #0x0
1084aff4  0520a0e1  cpy r2, r5
1084aff8  3810a0e3  mov r1, #0x38
1084affc  8a8400eb  bl 0x1086c22c
1084b000  1c009fe5  ldr r0, [0x1084b024]
1084b004  1930d6e5  ldrb r3, [r6,#0x19]
1084b008  10209fe5  ldr r2, [0x1084b020]
1084b00c  00008de5  str r0, [sp,#0x0]
1084b010  0c0094e5  ldr r0, [r4,#0xc]
1084b014  6a10a0e3  mov r1, #0x6a
1084b018  708100eb  bl 0x1086b5e0
1084b01c  f880bde8  ldmia sp!,{r3,r4,r5,r6,r7,pc}
