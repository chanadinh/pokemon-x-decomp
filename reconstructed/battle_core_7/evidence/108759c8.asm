108759c8  000a91ed  vldr.32 s0, [r1]
108759cc  0d0adfed  vldr.32 s1, [pc,#0x34]
108759d0  042091e5  ldr r2, [r1,#0x4]
108759d4  081091e5  ldr r1, [r1,#0x8]
108759d8  e00ab4ee  vcmpe.f32 s0, s1
108759dc  10faf1ee  vmrs apsr, fpscr
108759e0  0300002a  bcs 0x108759f4
108759e4  ac3290e5  ldr r3, [r0,#0x2ac]
108759e8  400ab1ee  vneg.f32 s0, s0
108759ec  01c0a0e3  mov r12, #0x1
108759f0  f4c1c3e5  strb r12, [r3,#0x1f4]
108759f4  ac0290e5  ldr r0, [r0,#0x2ac]
108759f8  790a80ed  vstr.32 s0, [r0,#0x1e4]
108759fc  e821a0e5  str r2, [r0,#0x1e8]!
10875a00  041080e5  str r1, [r0,#0x4]
10875a04  1eff2fe1  bx lr
