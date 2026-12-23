1080cb44  70402de9  stmdb sp!,{r4,r5,r6,lr}
1080cb48  0250a0e1  cpy r5, r2
1080cb4c  001092e5  ldr r1, [r2,#0x0]
1080cb50  086090e5  ldr r6, [r0,#0x8]
1080cb54  ff4001e2  and r4, r1, #0xff
1080cb58  180054e3  cmp r4, #0x18
1080cb5c  0300003a  bcc 0x1080cb70
1080cb60  0020a0e3  mov r2, #0x0
1080cb64  0210a0e1  cpy r1, r2
1080cb68  0200a0e1  cpy r0, r2
1080cb6c  08ceffeb  bl 0x10800394
1080cb70  044186e0  add r4, r6, r4, lsl #0x2
1080cb74  840094e5  ldr r0, [r4,#0x84]
1080cb78  000050e3  cmp r0, #0x0
1080cb7c  0300001a  bne 0x1080cb90
1080cb80  0020a0e3  mov r2, #0x0
1080cb84  0210a0e1  cpy r1, r2
1080cb88  0200a0e1  cpy r0, r2
1080cb8c  00ceffeb  bl 0x10800394
1080cb90  041095e5  ldr r1, [r5,#0x4]
1080cb94  840094e5  ldr r0, [r4,#0x84]
1080cb98  7110ffe6  uxth r1, r1
1080cb9c  7a8c01eb  bl 0x1086fd8c
1080cba0  0100a0e3  mov r0, #0x1
1080cba4  7080bde8  ldmia sp!,{r4,r5,r6,pc}
