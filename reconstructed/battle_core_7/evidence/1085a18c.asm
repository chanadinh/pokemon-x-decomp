1085a18c  70402de9  stmdb sp!,{r4,r5,r6,lr}
1085a190  0050a0e1  cpy r5, r0
1085a194  0160a0e1  cpy r6, r1
1085a198  0040a0e3  mov r4, #0x0
1085a19c  5c0695e5  ldr r0, [r5,#0x65c]
1085a1a0  0410a0e1  cpy r1, r4
1085a1a4  5c9afeeb  bl 0x10800b1c
1085a1a8  000050e3  cmp r0, #0x0
1085a1ac  00f020e3  nop
1085a1b0  0200000a  beq 0x1085a1c0
1085a1b4  5c0695e5  ldr r0, [r5,#0x65c]
1085a1b8  0410a0e1  cpy r1, r4
1085a1bc  a899feeb  bl 0x10800864
1085a1c0  014084e2  add r4, r4, #0x1
1085a1c4  020054e3  cmp r4, #0x2
1085a1c8  f3ffffba  blt 0x1085a19c
1085a1cc  5c0695e5  ldr r0, [r5,#0x65c]
1085a1d0  0120a0e3  mov r2, #0x1
1085a1d4  0610a0e1  cpy r1, r6
1085a1d8  a599feeb  bl 0x10800874
1085a1dc  5c0695e5  ldr r0, [r5,#0x65c]
1085a1e0  0120a0e3  mov r2, #0x1
1085a1e4  0610a0e1  cpy r1, r6
1085a1e8  df99feeb  bl 0x1080096c
1085a1ec  5c0695e5  ldr r0, [r5,#0x65c]
1085a1f0  0610a0e1  cpy r1, r6
1085a1f4  7040bde8  ldmia sp!,{r4,r5,r6,lr}
1085a1f8  000a9fed  vldr.32 s0, [pc]
1085a1fc  d899feea  b 0x10800964
