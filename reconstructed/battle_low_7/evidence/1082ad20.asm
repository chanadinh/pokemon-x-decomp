1082ad20  70402de9  stmdb sp!,{r4,r5,r6,lr}
1082ad24  0040a0e1  cpy r4, r0
1082ad28  5201d0e5  ldrb r0, [r0,#0x152]
1082ad2c  0160a0e1  cpy r6, r1
1082ad30  0250a0e1  cpy r5, r2
1082ad34  060050e1  cmp r0, r6
1082ad38  0300008a  bhi 0x1082ad4c
1082ad3c  0020a0e3  mov r2, #0x0
1082ad40  0210a0e1  cpy r1, r2
1082ad44  0200a0e1  cpy r0, r2
1082ad48  9155ffeb  bl 0x10800394
1082ad4c  860166e0  rsb r0, r6, r6, lsl #0x3
1082ad50  800084e0  add r0, r4, r0, lsl #0x1
1082ad54  1e11d0e5  ldrb r1, [r0,#0x11e]
1082ad58  050051e1  cmp r1, r5
1082ad5c  05104120  subcs r1, r1, r5
1082ad60  0010a033  movcc r1, #0x0
1082ad64  1e11c0e5  strb r1, [r0,#0x11e]
1082ad68  2211d0e5  ldrb r1, [r0,#0x122]
1082ad6c  000051e3  cmp r1, #0x0
1082ad70  0500000a  beq 0x1082ad8c
1082ad74  1e21d0e5  ldrb r2, [r0,#0x11e]
1082ad78  0610a0e1  cpy r1, r6
1082ad7c  1821c0e5  strb r2, [r0,#0x118]
1082ad80  000094e5  ldr r0, [r4,#0x0]
1082ad84  7040bde8  ldmia sp!,{r4,r5,r6,lr}
1082ad88  bb55ffea  b 0x1080047c
1082ad8c  7080bde8  ldmia sp!,{r4,r5,r6,pc}
