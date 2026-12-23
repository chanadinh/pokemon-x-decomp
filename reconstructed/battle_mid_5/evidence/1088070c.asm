1088070c  38402de9  stmdb sp!,{r3,r4,r5,lr}
10880710  0140a0e1  cpy r4, r1
10880714  0120a0e3  mov r2, #0x1
10880718  0d10a0e1  cpy r1, sp
1088071c  ea04feeb  bl 0x10801acc
10880720  000a9ded  vldr.32 s0, [sp]
10880724  050adfed  vldr.32 s1, [pc,#0x14]
10880728  e00ab4ee  vcmpe.f32 s0, s1
1088072c  10faf1ee  vmrs apsr, fpscr
10880730  030a9f3d  vldrcc.32 s0, [pc,#0xc]
10880734  000a8d3d  vstrcc.32 s0, [sp]
10880738  3e0a84ed  vstr.32 s0, [r4,#0xf8]
1088073c  3880bde8  ldmia sp!,{r3,r4,r5,pc}
