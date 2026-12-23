1080bb98  f8402de9  stmdb sp!,{r3,r4,r5,r6,r7,lr}
1080bb9c  0050a0e1  cpy r5, r0
1080bba0  0d10a0e1  cpy r1, sp
1080bba4  540090e5  ldr r0, [r0,#0x54]
1080bba8  18a301eb  bl 0x10874810
1080bbac  184095e5  ldr r4, [r5,#0x18]
1080bbb0  0070a0e1  cpy r7, r0
1080bbb4  000054e3  cmp r4, #0x0
1080bbb8  0f00000a  beq 0x1080bbfc
1080bbbc  0210d4e5  ldrb r1, [r4,#0x2]
1080bbc0  00009de5  ldr r0, [sp,#0x0]
1080bbc4  000051e3  cmp r1, #0x0
1080bbc8  0b00001a  bne 0x1080bbfc
1080bbcc  b030d4e1  ldrh r3, [r4,#0x0]
1080bbd0  012047e2  sub r2, r7, #0x1
1080bbd4  011080e2  add r1, r0, #0x1
1080bbd8  026083e0  add r6, r3, r2
1080bbdc  030b56e3  cmp r6, #0xc00
1080bbe0  0100a083  movhi r0, #0x1
1080bbe4  0200c485  strbhi r0, [r4,#0x2]
1080bbe8  0300008a  bhi 0x1080bbfc
1080bbec  040084e2  add r0, r4, #0x4
1080bbf0  030080e0  add r0, r0, r3
1080bbf4  0cd2ffeb  bl 0x1080042c
1080bbf8  b060c4e1  strh r6, [r4,#0x0]
1080bbfc  c40095e5  ldr r0, [r5,#0xc4]
1080bc00  000050e3  cmp r0, #0x0
1080bc04  0500000a  beq 0x1080bc20
1080bc08  00109de5  ldr r1, [sp,#0x0]
1080bc0c  0720a0e1  cpy r2, r7
1080bc10  bf1600eb  bl 0x10811714
1080bc14  00009de5  ldr r0, [sp,#0x0]
1080bc18  0000d0e5  ldrb r0, [r0,#0x0]
1080bc1c  9700c5e5  strb r0, [r5,#0x97]
1080bc20  0100a0e3  mov r0, #0x1
1080bc24  f880bde8  ldmia sp!,{r3,r4,r5,r6,r7,pc}
