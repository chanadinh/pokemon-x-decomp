108c78c0  10402de9  stmdb sp!,{r4,lr}
108c78c4  0040a0e1  cpy r4, r0
108c78c8  25aefeeb  bl 0x10873164
108c78cc  0a0050e3  cmp r0, #0xa
108c78d0  0010a0e1  cpy r1, r0
108c78d4  ff00a003  moveq r0, #0xff
108c78d8  0200000a  beq 0x108c78e8
108c78dc  0400a0e1  cpy r0, r4
108c78e0  1040bde8  ldmia sp!,{r4,lr}
108c78e4  1aacfeea  b 0x10872954
108c78e8  1080bde8  ldmia sp!,{r4,pc}
