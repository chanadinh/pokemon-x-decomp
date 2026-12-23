1086fde0  f0472de9  stmdb sp!,{r4,r5,r6,r7,r8,r9,r10,lr}
1086fde4  0040a0e1  cpy r4, r0
1086fde8  0150a0e1  cpy r5, r1
1086fdec  0270a0e1  cpy r7, r2
1086fdf0  0900d0e5  ldrb r0, [r0,#0x9]
1086fdf4  050050e1  cmp r0, r5
1086fdf8  0000a003  moveq r0, #0x0
1086fdfc  1900000a  beq 0x1086fe68
1086fe00  9c0294e5  ldr r0, [r4,#0x29c]
1086fe04  0a80a0e3  mov r8, #0xa
1086fe08  286084e2  add r6, r4, #0x28
1086fe0c  000050e3  cmp r0, #0x0
1086fe10  0090a0e3  mov r9, #0x0
1086fe14  0700000a  beq 0x1086fe38
1086fe18  340094e5  ldr r0, [r4,#0x34]
1086fe1c  000050e3  cmp r0, #0x0
1086fe20  0100000a  beq 0x1086fe2c
1086fe24  e774ffeb  bl 0x1084d1c8
1086fe28  0c9086e5  str r9, [r6,#0xc]
1086fe2c  0810a0e1  cpy r1, r8
1086fe30  0400a0e1  cpy r0, r4
1086fe34  bdffffeb  bl 0x1086fd30
1086fe38  000055e3  cmp r5, #0x0
1086fe3c  0700000a  beq 0x1086fe60
1086fe40  0800d4e5  ldrb r0, [r4,#0x8]
1086fe44  0530a0e1  cpy r3, r5
1086fe48  0a10a0e3  mov r1, #0xa
1086fe4c  050050e1  cmp r0, r5
1086fe50  0170a003  moveq r7, #0x1
1086fe54  0720a0e1  cpy r2, r7
1086fe58  0400a0e1  cpy r0, r4
1086fe5c  170500eb  bl 0x108712c0
1086fe60  0100a0e3  mov r0, #0x1
1086fe64  0950c4e5  strb r5, [r4,#0x9]
1086fe68  f087bde8  ldmia sp!,{r4,r5,r6,r7,r8,r9,r10,pc}
