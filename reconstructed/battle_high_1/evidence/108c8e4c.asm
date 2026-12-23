108c8e4c  70402de9  stmdb sp!,{r4,r5,r6,lr}
108c8e50  060051e3  cmp r1, #0x6
108c8e54  0040a0e1  cpy r4, r0
108c8e58  0150a0e1  cpy r5, r1
108c8e5c  0300003a  bcc 0x108c8e70
108c8e60  0020a0e3  mov r2, #0x0
108c8e64  0210a0e1  cpy r1, r2
108c8e68  0200a0e1  cpy r0, r2
108c8e6c  48ddfceb  bl 0x10800394
108c8e70  051185e0  add r1, r5, r5, lsl #0x2
108c8e74  045081e0  add r5, r1, r4
108c8e78  0800f5e5  ldrb r0, [r5,#0x8]!
108c8e7c  000050e3  cmp r0, #0x0
108c8e80  040094e5  ldr r0, [r4,#0x4]
108c8e84  001090e5  ldr r1, [r0,#0x0]
108c8e88  94109105  ldreq r1, [r1,#0x94]
108c8e8c  98109115  ldrne r1, [r1,#0x98]
108c8e90  31ff2fe1  blx r1
108c8e94  0210d5e5  ldrb r1, [r5,#0x2]
108c8e98  000051e1  cmp r1, r0
108c8e9c  0100a033  movcc r0, #0x1
108c8ea0  0000a023  movcs r0, #0x0
108c8ea4  7080bde8  ldmia sp!,{r4,r5,r6,pc}
