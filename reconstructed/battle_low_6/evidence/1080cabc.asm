1080cabc  70402de9  stmdb sp!,{r4,r5,r6,lr}
1080cac0  001092e5  ldr r1, [r2,#0x0]
1080cac4  085090e5  ldr r5, [r0,#0x8]
1080cac8  ff4001e2  and r4, r1, #0xff
1080cacc  180054e3  cmp r4, #0x18
1080cad0  0300003a  bcc 0x1080cae4
1080cad4  0020a0e3  mov r2, #0x0
1080cad8  0210a0e1  cpy r1, r2
1080cadc  0200a0e1  cpy r0, r2
1080cae0  2bceffeb  bl 0x10800394
1080cae4  044185e0  add r4, r5, r4, lsl #0x2
1080cae8  840094e5  ldr r0, [r4,#0x84]
1080caec  000050e3  cmp r0, #0x0
1080caf0  0300001a  bne 0x1080cb04
1080caf4  0020a0e3  mov r2, #0x0
1080caf8  0210a0e1  cpy r1, r2
1080cafc  0200a0e1  cpy r0, r2
1080cb00  23ceffeb  bl 0x10800394
1080cb04  840094e5  ldr r0, [r4,#0x84]
1080cb08  0110a0e3  mov r1, #0x1
1080cb0c  0020a0e3  mov r2, #0x0
1080cb10  013180e0  add r3, r0, r1, lsl #0x2
1080cb14  1c2083e5  str r2, [r3,#0x1c]
1080cb18  013080e0  add r3, r0, r1
1080cb1c  b420c3e5  strb r2, [r3,#0xb4]
1080cb20  7130ffe6  uxth r3, r1
1080cb24  020053e3  cmp r3, #0x2
1080cb28  40208005  streq r2, [r0,#0x40]
1080cb2c  011081e2  add r1, r1, #0x1
1080cb30  bd20c005  strbeq r2, [r0,#0xbd]
1080cb34  060051e3  cmp r1, #0x6
1080cb38  f4ffff3a  bcc 0x1080cb10
1080cb3c  0100a0e3  mov r0, #0x1
1080cb40  7080bde8  ldmia sp!,{r4,r5,r6,pc}
