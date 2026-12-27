0x1401fd210: mov    QWORD PTR [rsp+0x8],rbx
0x1401fd215: mov    QWORD PTR [rsp+0x10],rbp
0x1401fd21a: mov    QWORD PTR [rsp+0x18],rsi
0x1401fd21f: push   rdi
0x1401fd220: push   r14
0x1401fd222: push   r15
0x1401fd224: sub    rsp,0x20
0x1401fd228: mov    rdi,QWORD PTR [rcx+0x30]
0x1401fd22c: xor    ebx,ebx
0x1401fd22e: mov    rbp,QWORD PTR [rcx+0x38]
0x1401fd232: mov    rsi,rdx
0x1401fd235: sub    rbp,rdi
0x1401fd238: sar    rbp,0x3
0x1401fd23c: test   rbp,rbp
0x1401fd23f: je     0x1401fd289
0x1401fd241: mov    r14,QWORD PTR [rdx+0x18]
0x1401fd245: mov    r15,QWORD PTR [rdx+0x10]
0x1401fd249: nop    DWORD PTR [rax+0x0]
0x1401fd250: mov    rcx,QWORD PTR [rdi]
0x1401fd253: mov    rdx,rsi
0x1401fd256: cmp    r14,0xf
0x1401fd25a: jbe    0x1401fd25f
0x1401fd25c: mov    rdx,QWORD PTR [rsi]
0x1401fd25f: cmp    QWORD PTR [rcx+0x18],0xf
0x1401fd264: mov    r8,QWORD PTR [rcx+0x10]
0x1401fd268: jbe    0x1401fd26d
0x1401fd26a: mov    rcx,QWORD PTR [rcx]
0x1401fd26d: cmp    r8,r15
0x1401fd270: jne    0x1401fd27b
0x1401fd272: call   0x141558d84
0x1401fd277: test   eax,eax
0x1401fd279: je     0x1401fd2a7
0x1401fd27b: inc    ebx
0x1401fd27d: add    rdi,0x8
0x1401fd281: movsxd rax,ebx
0x1401fd284: cmp    rax,rbp
0x1401fd287: jb     0x1401fd250
0x1401fd289: mov    eax,0xffffffff
0x1401fd28e: mov    rbx,QWORD PTR [rsp+0x40]
0x1401fd293: mov    rbp,QWORD PTR [rsp+0x48]
0x1401fd298: mov    rsi,QWORD PTR [rsp+0x50]
0x1401fd29d: add    rsp,0x20
0x1401fd2a1: pop    r15
0x1401fd2a3: pop    r14
0x1401fd2a5: pop    rdi
0x1401fd2a6: ret
0x1401fd2a7: mov    eax,ebx
0x1401fd2a9: jmp    0x1401fd28e
