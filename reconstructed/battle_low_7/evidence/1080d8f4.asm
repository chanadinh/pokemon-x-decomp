1080d8f4  70402de9  stmdb sp!,{r4,r5,r6,lr}
1080d8f8  08d04de2  sub sp, sp, #0x8
1080d8fc  001092e5  ldr r1, [r2,#0x0]
1080d900  086090e5  ldr r6, [r0,#0x8]
1080d904  0240a0e1  cpy r4, r2
1080d908  ff5001e2  and r5, r1, #0xff
1080d90c  180055e3  cmp r5, #0x18
1080d910  0300003a  bcc 0x1080d924
1080d914  0020a0e3  mov r2, #0x0
1080d918  0210a0e1  cpy r1, r2
1080d91c  0200a0e1  cpy r0, r2
1080d920  9bcaffeb  bl 0x10800394
1080d924  055186e0  add r5, r6, r5, lsl #0x2
1080d928  840095e5  ldr r0, [r5,#0x84]
1080d92c  000050e3  cmp r0, #0x0
1080d930  0300001a  bne 0x1080d944
1080d934  0020a0e3  mov r2, #0x0
1080d938  0210a0e1  cpy r1, r2
1080d93c  0200a0e1  cpy r0, r2
1080d940  93caffeb  bl 0x10800394
1080d944  043084e2  add r3, r4, #0x4
1080d948  101094e5  ldr r1, [r4,#0x10]
1080d94c  0c2094e5  ldr r2, [r4,#0xc]
1080d950  081093e8  ldmia r3,{r3,r12}
1080d954  840095e5  ldr r0, [r5,#0x84]
1080d958  144094e5  ldr r4, [r4,#0x14]
1080d95c  b010cde1  strh r1, [sp,#0x0]
1080d960  0420cde5  strb r2, [sp,#0x4]
1080d964  0530cde5  strb r3, [sp,#0x5]
1080d968  0d10a0e1  cpy r1, sp
1080d96c  b240cde1  strh r4, [sp,#0x2]
1080d970  06c0cde5  strb r12, [sp,#0x6]
1080d974  948801eb  bl 0x1086fbcc
1080d978  08d08de2  add sp, sp, #0x8
1080d97c  0100a0e3  mov r0, #0x1
1080d980  7080bde8  ldmia sp!,{r4,r5,r6,pc}
