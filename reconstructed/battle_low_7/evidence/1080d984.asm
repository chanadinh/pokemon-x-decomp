1080d984  70402de9  stmdb sp!,{r4,r5,r6,lr}
1080d988  0250a0e1  cpy r5, r2
1080d98c  001092e5  ldr r1, [r2,#0x0]
1080d990  086090e5  ldr r6, [r0,#0x8]
1080d994  ff4001e2  and r4, r1, #0xff
1080d998  180054e3  cmp r4, #0x18
1080d99c  0300003a  bcc 0x1080d9b0
1080d9a0  0020a0e3  mov r2, #0x0
1080d9a4  0210a0e1  cpy r1, r2
1080d9a8  0200a0e1  cpy r0, r2
1080d9ac  78caffeb  bl 0x10800394
1080d9b0  044186e0  add r4, r6, r4, lsl #0x2
1080d9b4  840094e5  ldr r0, [r4,#0x84]
1080d9b8  000050e3  cmp r0, #0x0
1080d9bc  0300001a  bne 0x1080d9d0
1080d9c0  0020a0e3  mov r2, #0x0
1080d9c4  0210a0e1  cpy r1, r2
1080d9c8  0200a0e1  cpy r0, r2
1080d9cc  70caffeb  bl 0x10800394
1080d9d0  840094e5  ldr r0, [r4,#0x84]
1080d9d4  041095e5  ldr r1, [r5,#0x4]
1080d9d8  012c80e2  add r2, r0, #0x100
1080d9dc  ff0001e2  and r0, r1, #0xff
1080d9e0  be04c2e1  strh r0, [r2,#0x4e]
1080d9e4  0100a0e3  mov r0, #0x1
1080d9e8  7080bde8  ldmia sp!,{r4,r5,r6,pc}
