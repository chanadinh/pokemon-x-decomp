1080fec8  70402de9  stmdb sp!,{r4,r5,r6,lr}
1080fecc  001092e5  ldr r1, [r2,#0x0]
1080fed0  085090e5  ldr r5, [r0,#0x8]
1080fed4  ff4001e2  and r4, r1, #0xff
1080fed8  180054e3  cmp r4, #0x18
1080fedc  0300003a  bcc 0x1080fef0
1080fee0  0020a0e3  mov r2, #0x0
1080fee4  0210a0e1  cpy r1, r2
1080fee8  0200a0e1  cpy r0, r2
1080feec  28c1ffeb  bl 0x10800394
1080fef0  044185e0  add r4, r5, r4, lsl #0x2
1080fef4  840094e5  ldr r0, [r4,#0x84]
1080fef8  000050e3  cmp r0, #0x0
1080fefc  0300001a  bne 0x1080ff10
1080ff00  0020a0e3  mov r2, #0x0
1080ff04  0210a0e1  cpy r1, r2
1080ff08  0200a0e1  cpy r0, r2
1080ff0c  20c1ffeb  bl 0x10800394
1080ff10  840094e5  ldr r0, [r4,#0x84]
1080ff14  0010a0e3  mov r1, #0x0
1080ff18  b411c0e1  strh r1, [r0,#0x14]
1080ff1c  0100a0e3  mov r0, #0x1
1080ff20  7080bde8  ldmia sp!,{r4,r5,r6,pc}
