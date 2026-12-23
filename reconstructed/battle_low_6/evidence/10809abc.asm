10809abc  70402de9  stmdb sp!,{r4,r5,r6,lr}
10809ac0  0250a0e1  cpy r5, r2
10809ac4  001092e5  ldr r1, [r2,#0x0]
10809ac8  086090e5  ldr r6, [r0,#0x8]
10809acc  ff4001e2  and r4, r1, #0xff
10809ad0  180054e3  cmp r4, #0x18
10809ad4  0300003a  bcc 0x10809ae8
10809ad8  0020a0e3  mov r2, #0x0
10809adc  0210a0e1  cpy r1, r2
10809ae0  0200a0e1  cpy r0, r2
10809ae4  2adaffeb  bl 0x10800394
10809ae8  044186e0  add r4, r6, r4, lsl #0x2
10809aec  840094e5  ldr r0, [r4,#0x84]
10809af0  000050e3  cmp r0, #0x0
10809af4  0300001a  bne 0x10809b08
10809af8  0020a0e3  mov r2, #0x0
10809afc  0210a0e1  cpy r1, r2
10809b00  0200a0e1  cpy r0, r2
10809b04  22daffeb  bl 0x10800394
10809b08  041095e5  ldr r1, [r5,#0x4]
10809b0c  840094e5  ldr r0, [r4,#0x84]
10809b10  0118a0e1  mov r1, r1, lsl #0x10
10809b14  010c80e2  add r0, r0, #0x100
10809b18  2118b0e1  movs r1, r1, lsr #0x10
10809b1c  0110a003  moveq r1, #0x1
10809b20  b015c0e1  strh r1, [r0,#0x50]
10809b24  0100a0e3  mov r0, #0x1
10809b28  7080bde8  ldmia sp!,{r4,r5,r6,pc}
