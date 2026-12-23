1080d694  10402de9  stmdb sp!,{r4,lr}
1080d698  0140a0e1  cpy r4, r1
1080d69c  001091e5  ldr r1, [r1,#0x0]
1080d6a0  000051e3  cmp r1, #0x0
1080d6a4  0500000a  beq 0x1080d6c0
1080d6a8  c80090e5  ldr r0, [r0,#0xc8]
1080d6ac  59b000eb  bl 0x10839818
1080d6b0  000050e3  cmp r0, #0x0
1080d6b4  0e00000a  beq 0x1080d6f4
1080d6b8  0100a0e3  mov r0, #0x1
1080d6bc  1080bde8  ldmia sp!,{r4,pc}
1080d6c0  34309fe5  ldr r3, [0x1080d6fc]
1080d6c4  301090e5  ldr r1, [r0,#0x30]
1080d6c8  030051e1  cmp r1, r3
1080d6cc  34109005  ldreq r1, [r0,#0x34]
1080d6d0  00005103  cmpeq r1, #0x0
1080d6d4  f7ffff0a  beq 0x1080d6b8
1080d6d8  001092e5  ldr r1, [r2,#0x0]
1080d6dc  c80090e5  ldr r0, [r0,#0xc8]
1080d6e0  7110ffe6  uxth r1, r1
1080d6e4  bbaf00eb  bl 0x108395d8
1080d6e8  000094e5  ldr r0, [r4,#0x0]
1080d6ec  010080e2  add r0, r0, #0x1
1080d6f0  000084e5  str r0, [r4,#0x0]
1080d6f4  0000a0e3  mov r0, #0x0
1080d6f8  1080bde8  ldmia sp!,{r4,pc}
