10853d20  70402de9  stmdb sp!,{r4,r5,r6,lr}
10853d24  0060a0e1  cpy r6, r0
10853d28  74009fe5  ldr r0, [0x10853da4]
10853d2c  048b2ded  vpush {d8,d9}
10853d30  0c5090e5  ldr r5, [r0,#0xc]
10853d34  0600a0e1  cpy r0, r6
10853d38  b7b2feeb  bl 0x1080081c
10853d3c  0040a0e1  cpy r4, r0
10853d40  0600a0e1  cpy r0, r6
10853d44  ecb2feeb  bl 0x108008fc
10853d48  282084e2  add r2, r4, #0x28
10853d4c  100090e5  ldr r0, [r0,#0x10]
10853d50  038a92ec  vldmia r2, {s16,s17,s18}
10853d54  0c4094e5  ldr r4, [r4,#0xc]
10853d58  000054e3  cmp r4, #0x0
10853d5c  00005411  cmpne r4, r0
10853d60  0900001a  bne 0x10853d8c
10853d64  0c0095e5  ldr r0, [r5,#0xc]
10853d68  0010a0e3  mov r1, #0x0
10853d6c  d8b1feeb  bl 0x108004d4
10853d70  281080e2  add r1, r0, #0x28
10853d74  038a81ec  vstmia r1, {s16,s17,s18}
10853d78  b710d0e5  ldrb r1, [r0,#0xb7]
10853d7c  cf1001e2  and r1, r1, #0xcf
10853d80  b710c0e5  strb r1, [r0,#0xb7]
10853d84  048bbdec  vpop {d8,d9}
10853d88  7080bde8  ldmia sp!,{r4,r5,r6,pc}
10853d8c  281084e2  add r1, r4, #0x28
10853d90  030a91ec  vldmia r1, {s0,s1,s2}
10853d94  008a38ee  vadd.f32 s16, s16, s0
10853d98  a08a78ee  vadd.f32 s17, s17, s1
10853d9c  019a39ee  vadd.f32 s18, s18, s2
10853da0  ebffffea  b 0x10853d54
