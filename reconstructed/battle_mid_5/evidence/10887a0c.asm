10887a0c  38402de9  stmdb sp!,{r3,r4,r5,lr}
10887a10  0140a0e1  cpy r4, r1
10887a14  0120a0e3  mov r2, #0x1
10887a18  0d10a0e1  cpy r1, sp
10887a1c  b8e2fdeb  bl 0x10800504
10887a20  00009de5  ldr r0, [sp,#0x0]
10887a24  4c109fe5  ldr r1, [0x10887a78]
10887a28  0120a0e3  mov r2, #0x1
10887a2c  000184e0  add r0, r4, r0, lsl #0x2
10887a30  d00690e5  ldr r0, [r0,#0x6d0]
10887a34  000050e3  cmp r0, #0x0
10887a38  02005013  cmpne r0, #0x2
10887a3c  00008de5  str r0, [sp,#0x0]
10887a40  900194e5  ldr r0, [r4,#0x190]
10887a44  0500000a  beq 0x10887a60
10887a48  4b23c0e5  strb r2, [r0,#0x34b]
10887a4c  e42091e5  ldr r2, [r1,#0xe4]
10887a50  e01091e5  ldr r1, [r1,#0xe0]
10887a54  641380e5  str r1, [r0,#0x364]
10887a58  682380e5  str r2, [r0,#0x368]
10887a5c  3880bde8  ldmia sp!,{r3,r4,r5,pc}
10887a60  4a23c0e5  strb r2, [r0,#0x34a]
10887a64  cc2091e5  ldr r2, [r1,#0xcc]
10887a68  c81091e5  ldr r1, [r1,#0xc8]
10887a6c  5c1380e5  str r1, [r0,#0x35c]
10887a70  602380e5  str r2, [r0,#0x360]
10887a74  3880bde8  ldmia sp!,{r3,r4,r5,pc}
