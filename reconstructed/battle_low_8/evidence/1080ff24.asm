1080ff24  70402de9  stmdb sp!,{r4,r5,r6,lr}
1080ff28  0040a0e1  cpy r4, r0
1080ff2c  050092e8  ldmia r2,{r0,r2}
1080ff30  0150a0e1  cpy r5, r1
1080ff34  0260a0e3  mov r6, #0x2
1080ff38  ff1000e2  and r1, r0, #0xff
1080ff3c  000052e3  cmp r2, #0x0
1080ff40  002095e5  ldr r2, [r5,#0x0]
1080ff44  0100a013  movne r0, #0x1
1080ff48  0000a003  moveq r0, #0x0
1080ff4c  000052e3  cmp r2, #0x0
1080ff50  0900000a  beq 0x1080ff7c
1080ff54  010052e3  cmp r2, #0x1
1080ff58  0100a013  movne r0, #0x1
1080ff5c  0500001a  bne 0x1080ff78
1080ff60  c80094e5  ldr r0, [r4,#0xc8]
1080ff64  269301eb  bl 0x10874c04
1080ff68  000050e3  cmp r0, #0x0
1080ff6c  0000000a  beq 0x1080ff74
1080ff70  006085e5  str r6, [r5,#0x0]
1080ff74  0000a0e3  mov r0, #0x0
1080ff78  7080bde8  ldmia sp!,{r4,r5,r6,pc}
1080ff7c  000050e3  cmp r0, #0x0
1080ff80  faffff0a  beq 0x1080ff70
1080ff84  080094e5  ldr r0, [r4,#0x8]
1080ff88  118201eb  bl 0x108707d4
1080ff8c  0060a0e1  cpy r6, r0
1080ff90  4420a0e3  mov r2, #0x44
1080ff94  0110a0e3  mov r1, #0x1
1080ff98  7e0f84e2  add r0, r4, #0x1f8
1080ff9c  1b9001eb  bl 0x10874010
1080ffa0  1910d6e5  ldrb r1, [r6,#0x19]
1080ffa4  7e0f84e2  add r0, r4, #0x1f8
1080ffa8  0a9001eb  bl 0x10873fd8
1080ffac  c80094e5  ldr r0, [r4,#0xc8]
1080ffb0  7e1f84e2  add r1, r4, #0x1f8
1080ffb4  289001eb  bl 0x1087405c
1080ffb8  0100a0e3  mov r0, #0x1
1080ffbc  000085e5  str r0, [r5,#0x0]
1080ffc0  ebffffea  b 0x1080ff74
