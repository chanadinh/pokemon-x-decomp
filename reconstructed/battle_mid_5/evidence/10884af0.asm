10884af0  38402de9  stmdb sp!,{r3,r4,r5,lr}
10884af4  0140a0e1  cpy r4, r1
10884af8  0120a0e3  mov r2, #0x1
10884afc  0d10a0e1  cpy r1, sp
10884b00  7feefdeb  bl 0x10800504
10884b04  00009de5  ldr r0, [sp,#0x0]
10884b08  000050e3  cmp r0, #0x0
10884b0c  0120a013  movne r2, #0x1
10884b10  0020a003  moveq r2, #0x0
10884b14  0110a013  movne r1, #0x1
10884b18  0010a003  moveq r1, #0x0
10884b1c  0400a0e1  cpy r0, r4
10884b20  484bffeb  bl 0x10857848
10884b24  3880bde8  ldmia sp!,{r3,r4,r5,pc}
