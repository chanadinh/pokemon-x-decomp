108c8f08  10402de9  stmdb sp!,{r4,lr}
108c8f0c  0040a0e1  cpy r4, r0
108c8f10  0c0090e5  ldr r0, [r0,#0xc]
108c8f14  000050e3  cmp r0, #0x0
108c8f18  0b00000a  beq 0x108c8f4c
108c8f1c  000094e5  ldr r0, [r4,#0x0]
108c8f20  5c1090e5  ldr r1, [r0,#0x5c]
108c8f24  0400a0e1  cpy r0, r4
108c8f28  31ff2fe1  blx r1
108c8f2c  010050e3  cmp r0, #0x1
108c8f30  0700000a  beq 0x108c8f54
108c8f34  000094e5  ldr r0, [r4,#0x0]
108c8f38  5c1090e5  ldr r1, [r0,#0x5c]
108c8f3c  0400a0e1  cpy r0, r4
108c8f40  31ff2fe1  blx r1
108c8f44  030050e3  cmp r0, #0x3
108c8f48  0100000a  beq 0x108c8f54
108c8f4c  0000a0e3  mov r0, #0x0
108c8f50  1080bde8  ldmia sp!,{r4,pc}
108c8f54  0100a0e3  mov r0, #0x1
108c8f58  1080bde8  ldmia sp!,{r4,pc}
