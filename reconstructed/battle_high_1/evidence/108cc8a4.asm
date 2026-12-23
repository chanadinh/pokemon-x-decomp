108cc8a4  10402de9  stmdb sp!,{r4,lr}
108cc8a8  0040a0e1  cpy r4, r0
108cc8ac  340090e5  ldr r0, [r0,#0x34]
108cc8b0  000050e3  cmp r0, #0x0
108cc8b4  0200000a  beq 0x108cc8c4
108cc8b8  001090e5  ldr r1, [r0,#0x0]
108cc8bc  041091e5  ldr r1, [r1,#0x4]
108cc8c0  31ff2fe1  blx r1
108cc8c4  380094e5  ldr r0, [r4,#0x38]
108cc8c8  000050e3  cmp r0, #0x0
108cc8cc  0200000a  beq 0x108cc8dc
108cc8d0  001090e5  ldr r1, [r0,#0x0]
108cc8d4  041091e5  ldr r1, [r1,#0x4]
108cc8d8  31ff2fe1  blx r1
108cc8dc  3c0094e5  ldr r0, [r4,#0x3c]
108cc8e0  000050e3  cmp r0, #0x0
108cc8e4  0300000a  beq 0x108cc8f8
108cc8e8  001090e5  ldr r1, [r0,#0x0]
108cc8ec  041091e5  ldr r1, [r1,#0x4]
108cc8f0  1040bde8  ldmia sp!,{r4,lr}
108cc8f4  11ff2fe1  bx r1
108cc8f8  1080bde8  ldmia sp!,{r4,pc}
