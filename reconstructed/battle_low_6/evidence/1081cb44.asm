1081cb44  f0412de9  stmdb sp!,{r4,r5,r6,r7,r8,lr}
1081cb48  180051e3  cmp r1, #0x18
1081cb4c  0060a0e1  cpy r6, r0
1081cb50  0250a0e1  cpy r5, r2
1081cb54  028b2ded  vpush {d8}
1081cb58  08d04de2  sub sp, sp, #0x8
1081cb5c  087090e5  ldr r7, [r0,#0x8]
1081cb60  0a8a9ded  vldr.32 s16, [sp,#0x28]
1081cb64  0380a0e1  cpy r8, r3
1081cb68  0140a0e1  cpy r4, r1
1081cb6c  0300003a  bcc 0x1081cb80
1081cb70  0020a0e3  mov r2, #0x0
1081cb74  0210a0e1  cpy r1, r2
1081cb78  0200a0e1  cpy r0, r2
1081cb7c  048effeb  bl 0x10800394
1081cb80  044187e0  add r4, r7, r4, lsl #0x2
1081cb84  840094e5  ldr r0, [r4,#0x84]
1081cb88  000050e3  cmp r0, #0x0
1081cb8c  0300001a  bne 0x1081cba0
1081cb90  0020a0e3  mov r2, #0x0
1081cb94  0210a0e1  cpy r1, r2
1081cb98  0200a0e1  cpy r0, r2
1081cb9c  fc8dffeb  bl 0x10800394
1081cba0  847094e5  ldr r7, [r4,#0x84]
1081cba4  084096e5  ldr r4, [r6,#0x8]
1081cba8  180055e3  cmp r5, #0x18
1081cbac  0300003a  bcc 0x1081cbc0
1081cbb0  0020a0e3  mov r2, #0x0
1081cbb4  0210a0e1  cpy r1, r2
1081cbb8  0200a0e1  cpy r0, r2
1081cbbc  f48dffeb  bl 0x10800394
1081cbc0  054184e0  add r4, r4, r5, lsl #0x2
1081cbc4  840094e5  ldr r0, [r4,#0x84]
1081cbc8  000050e3  cmp r0, #0x0
1081cbcc  0300001a  bne 0x1081cbe0
1081cbd0  0020a0e3  mov r2, #0x0
1081cbd4  0210a0e1  cpy r1, r2
1081cbd8  0200a0e1  cpy r0, r2
1081cbdc  ec8dffeb  bl 0x10800394
1081cbe0  842094e5  ldr r2, [r4,#0x84]
1081cbe4  008a8ded  vstr.32 s16, [sp]
1081cbe8  0830a0e1  cpy r3, r8
1081cbec  0710a0e1  cpy r1, r7
1081cbf0  0600a0e1  cpy r0, r6
1081cbf4  720800eb  bl 0x1081edc4
1081cbf8  08d08de2  add sp, sp, #0x8
1081cbfc  028bbdec  vpop {d8}
1081cc00  f081bde8  ldmia sp!,{r4,r5,r6,r7,r8,pc}
