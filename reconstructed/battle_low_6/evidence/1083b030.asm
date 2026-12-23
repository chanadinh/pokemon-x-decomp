1083b030  f0412de9  stmdb sp!,{r4,r5,r6,r7,r8,lr}
1083b034  0040a0e1  cpy r4, r0
1083b038  0150a0e1  cpy r5, r1
1083b03c  b8809fe5  ldr r8, [0x1083b0fc]
1083b040  b8009fe5  ldr r0, [0x1083b100]
1083b044  6c1098e5  ldr r1, [r8,#0x6c]
1083b048  000051e1  cmp r1, r0
1083b04c  6c008815  strne r0, [r8,#0x6c]
1083b050  000094e5  ldr r0, [r4,#0x0]
1083b054  bc1090e5  ldr r1, [r0,#0xbc]
1083b058  0400a0e1  cpy r0, r4
1083b05c  31ff2fe1  blx r1
1083b060  000050e3  cmp r0, #0x0
1083b064  0c00000a  beq 0x1083b09c
1083b068  000055e3  cmp r5, #0x0
1083b06c  c800a003  moveq r0, #0xc8
1083b070  0700000a  beq 0x1083b094
1083b074  0400a0e1  cpy r0, r4
1083b078  1a7100eb  bl 0x108574e8
1083b07c  80009fe5  ldr r0, [0x1083b104]
1083b080  050190e7  ldr r0, [r0,r5,lsl #0x2]
1083b084  ff1000e2  and r1, r0, #0xff
1083b088  0400a0e1  cpy r0, r4
1083b08c  7e0500eb  bl 0x1083c68c
1083b090  6400a0e3  mov r0, #0x64
1083b094  b80684e5  str r0, [r4,#0x6b8]
1083b098  f081bde8  ldmia sp!,{r4,r5,r6,r7,r8,pc}
1083b09c  64009fe5  ldr r0, [0x1083b108]
1083b0a0  0070a0e3  mov r7, #0x0
1083b0a4  b87684e5  str r7, [r4,#0x6b8]
1083b0a8  6c1098e5  ldr r1, [r8,#0x6c]
1083b0ac  050190e7  ldr r0, [r0,r5,lsl #0x2]
1083b0b0  7060ffe6  uxth r6, r0
1083b0b4  50009fe5  ldr r0, [0x1083b10c]
1083b0b8  000051e1  cmp r1, r0
1083b0bc  6c008815  strne r0, [r8,#0x6c]
1083b0c0  060c84e2  add r0, r4, #0x600
1083b0c4  ca0080e2  add r0, r0, #0xca
1083b0c8  ff10a0e3  mov r1, #0xff
1083b0cc  0050a0e1  cpy r5, r0
1083b0d0  10d300eb  bl 0x1086fd18
1083b0d4  5d72c4e5  strb r7, [r4,#0x25d]
1083b0d8  c876c4e5  strb r7, [r4,#0x6c8]
1083b0dc  c976c4e5  strb r7, [r4,#0x6c9]
1083b0e0  0070c5e5  strb r7, [r5,#0x0]
1083b0e4  e06684e5  str r6, [r4,#0x6e0]
1083b0e8  0610a0e1  cpy r1, r6
1083b0ec  0400a0e1  cpy r0, r4
1083b0f0  b87684e5  str r7, [r4,#0x6b8]
1083b0f4  f041bde8  ldmia sp!,{r4,r5,r6,r7,r8,lr}
1083b0f8  d97800ea  b 0x10859464
