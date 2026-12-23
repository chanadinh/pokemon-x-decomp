10871bac  f0412de9  stmdb sp!,{r4,r5,r6,r7,r8,lr}
10871bb0  180051e3  cmp r1, #0x18
10871bb4  0040a0e1  cpy r4, r0
10871bb8  086090e5  ldr r6, [r0,#0x8]
10871bbc  0270a0e1  cpy r7, r2
10871bc0  0150a0e1  cpy r5, r1
10871bc4  0300003a  bcc 0x10871bd8
10871bc8  0020a0e3  mov r2, #0x0
10871bcc  0210a0e1  cpy r1, r2
10871bd0  0200a0e1  cpy r0, r2
10871bd4  ee39feeb  bl 0x10800394
10871bd8  055186e0  add r5, r6, r5, lsl #0x2
10871bdc  840095e5  ldr r0, [r5,#0x84]
10871be0  000050e3  cmp r0, #0x0
10871be4  0300001a  bne 0x10871bf8
10871be8  0020a0e3  mov r2, #0x0
10871bec  0210a0e1  cpy r1, r2
10871bf0  0200a0e1  cpy r0, r2
10871bf4  e639feeb  bl 0x10800394
10871bf8  842095e5  ldr r2, [r5,#0x84]
10871bfc  d400c4e1  ldrd r0, r1, [r4,#0x4]
10871c00  0730a0e1  cpy r3, r7
10871c04  f041bde8  ldmia sp!,{r4,r5,r6,r7,r8,lr}
10871c08  0000a0e1  cpy r0, r0
