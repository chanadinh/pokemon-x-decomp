10808ab4  70402de9  stmdb sp!,{r4,r5,r6,lr}
10808ab8  001092e5  ldr r1, [r2,#0x0]
10808abc  085090e5  ldr r5, [r0,#0x8]
10808ac0  ff4001e2  and r4, r1, #0xff
10808ac4  180054e3  cmp r4, #0x18
10808ac8  0300003a  bcc 0x10808adc
10808acc  0020a0e3  mov r2, #0x0
10808ad0  0210a0e1  cpy r1, r2
10808ad4  0200a0e1  cpy r0, r2
10808ad8  2ddeffeb  bl 0x10800394
10808adc  044185e0  add r4, r5, r4, lsl #0x2
10808ae0  840094e5  ldr r0, [r4,#0x84]
10808ae4  000050e3  cmp r0, #0x0
10808ae8  0300001a  bne 0x10808afc
10808aec  0020a0e3  mov r2, #0x0
10808af0  0210a0e1  cpy r1, r2
10808af4  0200a0e1  cpy r0, r2
10808af8  25deffeb  bl 0x10800394
10808afc  840094e5  ldr r0, [r4,#0x84]
10808b00  9b8700eb  bl 0x1082a974
10808b04  0100a0e3  mov r0, #0x1
10808b08  7080bde8  ldmia sp!,{r4,r5,r6,pc}
