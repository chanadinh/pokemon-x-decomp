108ccebc  10402de9  stmdb sp!,{r4,lr}
108ccec0  0040a0e1  cpy r4, r0
108ccec4  50009fe5  ldr r0, [0x108ccf1c]
108ccec8  000084e5  str r0, [r4,#0x0]
108ccecc  340094e5  ldr r0, [r4,#0x34]
108cced0  000050e3  cmp r0, #0x0
108cced4  0200000a  beq 0x108ccee4
108cced8  001090e5  ldr r1, [r0,#0x0]
108ccedc  041091e5  ldr r1, [r1,#0x4]
108ccee0  31ff2fe1  blx r1
108ccee4  380094e5  ldr r0, [r4,#0x38]
108ccee8  000050e3  cmp r0, #0x0
108cceec  0200000a  beq 0x108ccefc
108ccef0  001090e5  ldr r1, [r0,#0x0]
108ccef4  041091e5  ldr r1, [r1,#0x4]
108ccef8  31ff2fe1  blx r1
108ccefc  3c0094e5  ldr r0, [r4,#0x3c]
108ccf00  000050e3  cmp r0, #0x0
108ccf04  0200000a  beq 0x108ccf14
108ccf08  001090e5  ldr r1, [r0,#0x0]
108ccf0c  041091e5  ldr r1, [r1,#0x4]
108ccf10  31ff2fe1  blx r1
108ccf14  0400a0e1  cpy r0, r4
108ccf18  1080bde8  ldmia sp!,{r4,pc}
