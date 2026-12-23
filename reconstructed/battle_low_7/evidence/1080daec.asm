1080daec  70402de9  stmdb sp!,{r4,r5,r6,lr}
1080daf0  0240a0e1  cpy r4, r2
1080daf4  001092e5  ldr r1, [r2,#0x0]
1080daf8  086090e5  ldr r6, [r0,#0x8]
1080dafc  ff5001e2  and r5, r1, #0xff
1080db00  180055e3  cmp r5, #0x18
1080db04  0300003a  bcc 0x1080db18
1080db08  0020a0e3  mov r2, #0x0
1080db0c  0210a0e1  cpy r1, r2
1080db10  0200a0e1  cpy r0, r2
1080db14  1ecaffeb  bl 0x10800394
1080db18  055186e0  add r5, r6, r5, lsl #0x2
1080db1c  840095e5  ldr r0, [r5,#0x84]
1080db20  000050e3  cmp r0, #0x0
1080db24  0300001a  bne 0x1080db38
1080db28  0020a0e3  mov r2, #0x0
1080db2c  0210a0e1  cpy r1, r2
1080db30  0200a0e1  cpy r0, r2
1080db34  16caffeb  bl 0x10800394
1080db38  040084e2  add r0, r4, #0x4
1080db3c  841095e5  ldr r1, [r5,#0x84]
1080db40  050090e8  ldmia r0,{r0,r2}
1080db44  0c3094e5  ldr r3, [r4,#0xc]
1080db48  ff5000e2  and r5, r0, #0xff
1080db4c  100094e5  ldr r0, [r4,#0x10]
1080db50  144094e5  ldr r4, [r4,#0x14]
1080db54  000052e3  cmp r2, #0x0
1080db58  0120a013  movne r2, #0x1
1080db5c  70c0ffe6  uxth r12, r0
1080db60  010c81e2  add r0, r1, #0x100
1080db64  b066d0e1  ldrh r6, [r0,#0x60]
1080db68  b246c0e1  strh r4, [r0,#0x62]
1080db6c  b0c6c0e1  strh r12, [r0,#0x60]
1080db70  5e51c1e5  strb r5, [r1,#0x15e]
1080db74  0c0056e1  cmp r6, r12
1080db78  5731c1e5  strb r3, [r1,#0x157]
1080db7c  bc25c011  strhne r2, [r0,#0x5c]
1080db80  0400001a  bne 0x1080db98
1080db84  000052e3  cmp r2, #0x0
1080db88  bc15d011  ldrhne r1, [r0,#0x5c]
1080db8c  01108112  addne r1, r1, #0x1
1080db90  0010a003  moveq r1, #0x0
1080db94  bc15c0e1  strh r1, [r0,#0x5c]
1080db98  0100a0e3  mov r0, #0x1
1080db9c  7080bde8  ldmia sp!,{r4,r5,r6,pc}
