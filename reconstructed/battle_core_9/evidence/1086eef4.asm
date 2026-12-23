1086eef4  ff4f2de9  stmdb sp!,{r0,r1,r2,r3,r4,r5,r6,r7,r8,r9,r10,r11,lr}
1086eef8  0cd04de2  sub sp, sp, #0xc
1086eefc  0070a0e1  cpy r7, r0
1086ef00  0290a0e1  cpy r9, r2
1086ef04  03b0a0e1  cpy r11, r3
1086ef08  e4009fe5  ldr r0, [0x1086eff4]
1086ef0c  0000d0e5  ldrb r0, [r0,#0x0]
1086ef10  000050e3  cmp r0, #0x0
1086ef14  3700001b  blne 0x1086eff8
1086ef18  7b00ffe6  uxth r0, r11
1086ef1c  0040a0e3  mov r4, #0x0
1086ef20  04008de5  str r0, [sp,#0x4]
1086ef24  840084e0  add r0, r4, r4, lsl #0x1
1086ef28  000187e0  add r0, r7, r0, lsl #0x2
1086ef2c  1c0080e2  add r0, r0, #0x1c
1086ef30  0b10d0e5  ldrb r1, [r0,#0xb]
1086ef34  ff0051e3  cmp r1, #0xff
1086ef38  2800000a  beq 0x1086efe0
1086ef3c  005090e5  ldr r5, [r0,#0x0]
1086ef40  10609de5  ldr r6, [sp,#0x10]
1086ef44  0b80a0e1  cpy r8, r11
1086ef48  17ac85e2  add r10, r5, #0x1700
1086ef4c  82a08ae2  add r10, r10, #0x82
1086ef50  0000dae5  ldrb r0, [r10,#0x0]
1086ef54  000050e3  cmp r0, #0x0
1086ef58  0300000a  beq 0x1086ef6c
1086ef5c  0020a0e3  mov r2, #0x0
1086ef60  0210a0e1  cpy r1, r2
1086ef64  0200a0e1  cpy r0, r2
1086ef68  0945feeb  bl 0x10800394
1086ef6c  0100a0e3  mov r0, #0x1
1086ef70  0000cae5  strb r0, [r10,#0x0]
1086ef74  5e1da0e3  mov r1, #0x1780
1086ef78  0c0041e2  sub r0, r1, #0xc
1086ef7c  0560c1e7  strb r6, [r1,r5]
1086ef80  06a0a0e1  cpy r10, r6
1086ef84  000058e1  cmp r8, r0
1086ef88  086085e2  add r6, r5, #0x8
1086ef8c  00908de5  str r9, [sp,#0x0]
1086ef90  0300003a  bcc 0x1086efa4
1086ef94  0020a0e3  mov r2, #0x0
1086ef98  0210a0e1  cpy r1, r2
1086ef9c  0200a0e1  cpy r0, r2
1086efa0  ff44feeb  bl 0x108003a4
1086efa4  b0a0c6e1  strh r10, [r6,#0x0]
1086efa8  04009de5  ldr r0, [sp,#0x4]
1086efac  0820a0e1  cpy r2, r8
1086efb0  b200c6e1  strh r0, [r6,#0x2]
1086efb4  00109de5  ldr r1, [sp,#0x0]
1086efb8  040086e2  add r0, r6, #0x4
1086efbc  1a45feeb  bl 0x1080042c
1086efc0  0010a0e3  mov r1, #0x0
1086efc4  170c85e2  add r0, r5, #0x1700
1086efc8  830080e2  add r0, r0, #0x83
1086efcc  001085e5  str r1, [r5,#0x0]
1086efd0  041085e5  str r1, [r5,#0x4]
1086efd4  0010d0e5  ldrb r1, [r0,#0x0]
1086efd8  0f10c1e3  bic r1, r1, #0xf
1086efdc  0010c0e5  strb r1, [r0,#0x0]
1086efe0  014084e2  add r4, r4, #0x1
1086efe4  040054e3  cmp r4, #0x4
1086efe8  cdffff3a  bcc 0x1086ef24
1086efec  1cd08de2  add sp, sp, #0x1c
1086eff0  f08fbde8  ldmia sp!,{r4,r5,r6,r7,r8,r9,r10,r11,pc}
