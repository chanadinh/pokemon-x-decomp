108ccf20  10402de9  stmdb sp!,{r4,lr}
108ccf24  0040a0e1  cpy r4, r0
108ccf28  340090e5  ldr r0, [r0,#0x34]
108ccf2c  000050e3  cmp r0, #0x0
108ccf30  0200000a  beq 0x108ccf40
108ccf34  001090e5  ldr r1, [r0,#0x0]
108ccf38  041091e5  ldr r1, [r1,#0x4]
108ccf3c  31ff2fe1  blx r1
108ccf40  380094e5  ldr r0, [r4,#0x38]
108ccf44  000050e3  cmp r0, #0x0
108ccf48  0200000a  beq 0x108ccf58
108ccf4c  001090e5  ldr r1, [r0,#0x0]
108ccf50  041091e5  ldr r1, [r1,#0x4]
108ccf54  31ff2fe1  blx r1
108ccf58  3c0094e5  ldr r0, [r4,#0x3c]
108ccf5c  000050e3  cmp r0, #0x0
108ccf60  0300000a  beq 0x108ccf74
108ccf64  001090e5  ldr r1, [r0,#0x0]
108ccf68  041091e5  ldr r1, [r1,#0x4]
108ccf6c  1040bde8  ldmia sp!,{r4,lr}
108ccf70  11ff2fe1  bx r1
108ccf74  1080bde8  ldmia sp!,{r4,pc}
