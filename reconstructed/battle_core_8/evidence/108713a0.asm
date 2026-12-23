108713a0  b021d0e1  ldrh r2, [r0,#0x10]
108713a4  6430a0e3  mov r3, #0x64
108713a8  be10d0e1  ldrh r1, [r0,#0xe]
108713ac  0f3b9fed  vldr.64 d3, [pc,#0x3c]
108713b0  920300e0  mul r0, r2, r3
108713b4  101a01ee  vmov s2, r1
108713b8  0e2b9fed  vldr.64 d2, [pc,#0x38]
108713bc  900a01ee  vmov s3, r0
108713c0  0e0b9fed  vldr.64 d0, [pc,#0x38]
108713c4  415bb8ee  vcvt.f64.u32 d5, s2
108713c8  614bb8ee  vcvt.f64.u32 d4, s3
108713cc  051b84ee  vdiv.f64 d1, d4, d5
108713d0  c31bb4ee  vcmpe.f64 d1, d3
108713d4  10faf1ee  vmrs apsr, fpscr
108713d8  020b01ce  vmlagt.f64 d0, d1, d2
108713dc  020b11de  vnmlsle.f64 d0, d1, d2
108713e0  c00bbdee  vcvt.s32.f64 s0, d0
108713e4  100a10ee  vmov r0, s0
108713e8  1eff2fe1  bx lr
