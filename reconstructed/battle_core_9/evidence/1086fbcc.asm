1086fbcc  f05f2de9  stmdb sp!,{r4,r5,r6,r7,r8,r9,r10,r11,r12,lr}
1086fbd0  0050a0e1  cpy r5, r0
1086fbd4  01b0a0e1  cpy r11, r1
1086fbd8  0562d0e5  ldrb r6, [r0,#0x205]
1086fbdc  067080e0  add r7, r0, r6
1086fbe0  0202d7e5  ldrb r0, [r7,#0x202]
1086fbe4  060050e3  cmp r0, #0x6
1086fbe8  1b00001a  bne 0x1086fc5c
1086fbec  860086e0  add r0, r6, r6, lsl #0x1
1086fbf0  004285e0  add r4, r5, r0, lsl #0x4
1086fbf4  011c84e2  add r1, r4, #0x100
1086fbf8  7a1081e2  add r1, r1, #0x7a
1086fbfc  010c84e2  add r0, r4, #0x100
1086fc00  0180a0e1  cpy r8, r1
1086fc04  720080e2  add r0, r0, #0x72
1086fc08  fb1200eb  bl 0x108747fc
1086fc0c  019c84e2  add r9, r4, #0x100
1086fc10  829089e2  add r9, r9, #0x82
1086fc14  0800a0e1  cpy r0, r8
1086fc18  0910a0e1  cpy r1, r9
1086fc1c  f61200eb  bl 0x108747fc
1086fc20  011c84e2  add r1, r4, #0x100
1086fc24  8a1081e2  add r1, r1, #0x8a
1086fc28  01a0a0e1  cpy r10, r1
1086fc2c  0900a0e1  cpy r0, r9
1086fc30  f11200eb  bl 0x108747fc
1086fc34  018c84e2  add r8, r4, #0x100
1086fc38  928088e2  add r8, r8, #0x92
1086fc3c  0a00a0e1  cpy r0, r10
1086fc40  0810a0e1  cpy r1, r8
1086fc44  ec1200eb  bl 0x108747fc
1086fc48  011c84e2  add r1, r4, #0x100
1086fc4c  9a1081e2  add r1, r1, #0x9a
1086fc50  0800a0e1  cpy r0, r8
1086fc54  e81200eb  bl 0x108747fc
1086fc58  0500a0e3  mov r0, #0x5
1086fc5c  862086e0  add r2, r6, r6, lsl #0x1
1086fc60  0b10a0e1  cpy r1, r11
1086fc64  022285e0  add r2, r5, r2, lsl #0x4
1086fc68  800182e0  add r0, r2, r0, lsl #0x3
1086fc6c  010c80e2  add r0, r0, #0x100
1086fc70  720080e2  add r0, r0, #0x72
1086fc74  e01200eb  bl 0x108747fc
1086fc78  0202d7e5  ldrb r0, [r7,#0x202]
1086fc7c  060050e3  cmp r0, #0x6
1086fc80  01008032  addcc r0, r0, #0x1
1086fc84  0202c735  strbcc r0, [r7,#0x202]
1086fc88  f09fbde8  ldmia sp!,{r4,r5,r6,r7,r8,r9,r10,r11,r12,pc}
