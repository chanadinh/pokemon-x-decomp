10871b10  f0402de9  stmdb sp!,{r4,r5,r6,r7,lr}
10871b14  0cd04de2  sub sp, sp, #0xc
10871b18  0a0051e3  cmp r1, #0xa
10871b1c  0040a0e1  cpy r4, r0
10871b20  0150a0e1  cpy r5, r1
10871b24  04608de2  add r6, sp, #0x4
10871b28  0d70a0e1  cpy r7, sp
10871b2c  0300003a  bcc 0x10871b40
10871b30  0020a0e3  mov r2, #0x0
10871b34  0210a0e1  cpy r1, r2
10871b38  0200a0e1  cpy r0, r2
10871b3c  143afeeb  bl 0x10800394
10871b40  050084e0  add r0, r4, r5
10871b44  0510a0e1  cpy r1, r5
10871b48  ec07d0e5  ldrb r0, [r0,#0x7ec]
10871b4c  040050e3  cmp r0, #0x4
10871b50  0400cde5  strb r0, [sp,#0x4]
10871b54  0000a003  moveq r0, #0x0
10871b58  0000cd05  strbeq r0, [sp,#0x0]
10871b5c  0f00000a  beq 0x10871ba0
10871b60  000051e3  cmp r1, #0x0
10871b64  0020d615  ldrbne r2, [r6,#0x0]
10871b68  010045e2  sub r0, r5, #0x1
10871b6c  ff0000e2  and r0, r0, #0xff
10871b70  0010a0e3  mov r1, #0x0
10871b74  0800000a  beq 0x10871b9c
10871b78  003084e0  add r3, r4, r0
10871b7c  ec37d3e5  ldrb r3, [r3,#0x7ec]
10871b80  020053e1  cmp r3, r2
10871b84  01108102  addeq r1, r1, #0x1
10871b88  ff100102  andeq r1, r1, #0xff
10871b8c  000050e3  cmp r0, #0x0
10871b90  013040e2  sub r3, r0, #0x1
10871b94  ff0003e2  and r0, r3, #0xff
10871b98  f6ffff1a  bne 0x10871b78
10871b9c  0010c7e5  strb r1, [r7,#0x0]
10871ba0  0000dde5  ldrb r0, [sp,#0x0]
10871ba4  0cd08de2  add sp, sp, #0xc
10871ba8  f080bde8  ldmia sp!,{r4,r5,r6,r7,pc}
