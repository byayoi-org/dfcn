0x14076f540: mov    QWORD PTR [rsp+0x8],rbx
0x14076f545: mov    QWORD PTR [rsp+0x10],rsi
0x14076f54a: mov    QWORD PTR [rsp+0x18],rdi
0x14076f54f: push   rbp
0x14076f550: push   r12
0x14076f552: push   r13
0x14076f554: push   r14
0x14076f556: push   r15
0x14076f558: mov    rbp,rsp
0x14076f55b: sub    rsp,0x60
0x14076f55f: mov    r13,r8
0x14076f562: mov    rbx,rdx
0x14076f565: xorps  xmm0,xmm0
0x14076f568: movdqu XMMWORD PTR [rbp-0x20],xmm0
0x14076f56d: mov    QWORD PTR [rbp-0x10],0x0
0x14076f575: movdqu XMMWORD PTR [rbp-0x38],xmm0
0x14076f57a: mov    QWORD PTR [rbp-0x28],0x0
0x14076f582: lea    r8,[rbp-0x38]
0x14076f586: lea    rdx,[rbp-0x20]
0x14076f58a: call   0x14076e250
0x14076f58f: mov    rax,QWORD PTR [rbp-0x18]
0x14076f593: sub    rax,QWORD PTR [rbp-0x20]
0x14076f597: sar    rax,0x3
0x14076f59b: sub    eax,0x1
0x14076f59e: movsxd rdi,eax
0x14076f5a1: js     0x14076f5f1
0x14076f5a3: nop    DWORD PTR [rax+0x0]
0x14076f5a7: nop    WORD PTR [rax+rax*1+0x0]
0x14076f5b0: mov    rdx,QWORD PTR [rbp-0x20]
0x14076f5b4: mov    rdx,QWORD PTR [rdx+rdi*8]
0x14076f5b8: lea    rcx,[rip+0x1da7011]        # 0x1425165d0
0x14076f5bf: call   0x1406d6190
0x14076f5c4: mov    DWORD PTR [rbp+0x48],eax
0x14076f5c7: cmp    eax,0xffffffff
0x14076f5ca: je     0x14076f5eb
0x14076f5cc: mov    rdx,QWORD PTR [rbx+0x8]
0x14076f5d0: cmp    rdx,QWORD PTR [rbx+0x10]
0x14076f5d4: je     0x14076f5df
0x14076f5d6: mov    DWORD PTR [rdx],eax
0x14076f5d8: add    QWORD PTR [rbx+0x8],0x4
0x14076f5dd: jmp    0x14076f5eb
0x14076f5df: lea    r8,[rbp+0x48]
0x14076f5e3: mov    rcx,rbx
0x14076f5e6: call   0x1400723e0
0x14076f5eb: sub    rdi,0x1
0x14076f5ef: jns    0x14076f5b0
0x14076f5f1: mov    rcx,QWORD PTR [rbp-0x30]
0x14076f5f5: mov    rax,rcx
0x14076f5f8: mov    r15,QWORD PTR [rbp-0x38]
0x14076f5fc: sub    rax,r15
0x14076f5ff: sar    rax,0x3
0x14076f603: sub    eax,0x1
0x14076f606: cdqe
0x14076f608: mov    QWORD PTR [rbp-0x40],rax
0x14076f60c: js     0x14076f6be
0x14076f612: mov    rsi,QWORD PTR [r15+rax*8]
0x14076f616: xor    ebx,ebx
0x14076f618: mov    r14,QWORD PTR [rip+0x1da6fd1]        # 0x1425165f0
0x14076f61f: mov    rdi,QWORD PTR [rip+0x1da6fc2]        # 0x1425165e8
0x14076f626: sub    r14,rdi
0x14076f629: sar    r14,0x3
0x14076f62d: test   r14,r14
0x14076f630: je     0x14076f67e
0x14076f632: mov    r12,QWORD PTR [rsi+0x18]
0x14076f636: data16 nop WORD PTR [rax+rax*1+0x0]
0x14076f640: mov    rcx,QWORD PTR [rdi]
0x14076f643: mov    rdx,rsi
0x14076f646: cmp    r12,0xf
0x14076f64a: jbe    0x14076f64f
0x14076f64c: mov    rdx,QWORD PTR [rsi]
0x14076f64f: mov    r8,QWORD PTR [rcx+0x10]
0x14076f653: cmp    QWORD PTR [rcx+0x18],0xf
0x14076f658: jbe    0x14076f65d
0x14076f65a: mov    rcx,QWORD PTR [rcx]
0x14076f65d: cmp    r8,QWORD PTR [rsi+0x10]
0x14076f661: jne    0x14076f66c
0x14076f663: call   0x141558d84
0x14076f668: test   eax,eax
0x14076f66a: je     0x14076f687
0x14076f66c: inc    ebx
0x14076f66e: add    rdi,0x8
0x14076f672: movsxd rax,ebx
0x14076f675: cmp    rax,r14
0x14076f678: jb     0x14076f640
0x14076f67a: mov    rax,QWORD PTR [rbp-0x40]
0x14076f67e: mov    DWORD PTR [rbp+0x48],0xffffffff
0x14076f685: jmp    0x14076f6ac
0x14076f687: mov    DWORD PTR [rbp+0x48],ebx
0x14076f68a: cmp    ebx,0xffffffff
0x14076f68d: je     0x14076f6a8
0x14076f68f: mov    rdx,QWORD PTR [r13+0x8]
0x14076f693: cmp    rdx,QWORD PTR [r13+0x10]
0x14076f697: je     0x14076f7be
0x14076f69d: mov    DWORD PTR [rdx],ebx
0x14076f69f: add    QWORD PTR [r13+0x8],0x4
0x14076f6a4: mov    r15,QWORD PTR [rbp-0x38]
0x14076f6a8: mov    rax,QWORD PTR [rbp-0x40]
0x14076f6ac: sub    rax,0x1
0x14076f6b0: mov    QWORD PTR [rbp-0x40],rax
0x14076f6b4: jns    0x14076f612
0x14076f6ba: mov    rcx,QWORD PTR [rbp-0x30]
0x14076f6be: mov    rax,rcx
0x14076f6c1: sub    rax,r15
0x14076f6c4: sar    rax,0x3
0x14076f6c8: test   rax,rax
0x14076f6cb: je     0x14076f726
0x14076f6cd: nop    DWORD PTR [rax]
0x14076f6d0: mov    rbx,QWORD PTR [r15]
0x14076f6d3: test   rbx,rbx
0x14076f6d6: je     0x14076f6f5
0x14076f6d8: mov    rcx,rbx
0x14076f6db: call   0x140070e10
0x14076f6e0: mov    edx,0x20
0x14076f6e5: mov    rcx,rbx
0x14076f6e8: call   0x1415575f0
0x14076f6ed: mov    rcx,QWORD PTR [rbp-0x30]
0x14076f6f1: mov    r15,QWORD PTR [rbp-0x38]
0x14076f6f5: lea    rdx,[r15+0x8]
0x14076f6f9: sub    rcx,rdx
0x14076f6fc: mov    r8,rcx
0x14076f6ff: mov    rcx,r15
0x14076f702: call   0x141558d8a
0x14076f707: mov    rcx,QWORD PTR [rbp-0x30]
0x14076f70b: sub    rcx,0x8
0x14076f70f: mov    QWORD PTR [rbp-0x30],rcx
0x14076f713: mov    rax,rcx
0x14076f716: mov    r15,QWORD PTR [rbp-0x38]
0x14076f71a: sub    rax,r15
0x14076f71d: sar    rax,0x3
0x14076f721: test   rax,rax
0x14076f724: jne    0x14076f6d0
0x14076f726: lea    rcx,[rbp-0x38]
0x14076f72a: call   0x140068130
0x14076f72f: nop
0x14076f730: mov    r8,QWORD PTR [rbp-0x18]
0x14076f734: mov    rax,r8
0x14076f737: mov    rcx,QWORD PTR [rbp-0x20]
0x14076f73b: sub    rax,rcx
0x14076f73e: sar    rax,0x3
0x14076f742: test   rax,rax
0x14076f745: je     0x14076f797
0x14076f747: mov    rbx,QWORD PTR [rcx]
0x14076f74a: test   rbx,rbx
0x14076f74d: je     0x14076f76c
0x14076f74f: mov    rcx,rbx
0x14076f752: call   0x140070e10
0x14076f757: mov    edx,0x20
0x14076f75c: mov    rcx,rbx
0x14076f75f: call   0x1415575f0
0x14076f764: mov    r8,QWORD PTR [rbp-0x18]
0x14076f768: mov    rcx,QWORD PTR [rbp-0x20]
0x14076f76c: lea    rdx,[rcx+0x8]
0x14076f770: sub    r8,rdx
0x14076f773: call   0x141558d8a
0x14076f778: mov    r8,QWORD PTR [rbp-0x18]
0x14076f77c: sub    r8,0x8
0x14076f780: mov    QWORD PTR [rbp-0x18],r8
0x14076f784: mov    rax,r8
0x14076f787: mov    rcx,QWORD PTR [rbp-0x20]
0x14076f78b: sub    rax,rcx
0x14076f78e: sar    rax,0x3
0x14076f792: test   rax,rax
0x14076f795: jne    0x14076f747
0x14076f797: lea    rcx,[rbp-0x20]
0x14076f79b: call   0x140068130
0x14076f7a0: lea    r11,[rsp+0x60]
0x14076f7a5: mov    rbx,QWORD PTR [r11+0x30]
0x14076f7a9: mov    rsi,QWORD PTR [r11+0x38]
0x14076f7ad: mov    rdi,QWORD PTR [r11+0x40]
0x14076f7b1: mov    rsp,r11
0x14076f7b4: pop    r15
0x14076f7b6: pop    r14
0x14076f7b8: pop    r13
0x14076f7ba: pop    r12
0x14076f7bc: pop    rbp
0x14076f7bd: ret
0x14076f7be: lea    r8,[rbp+0x48]
0x14076f7c2: mov    rcx,r13
0x14076f7c5: call   0x1400723e0
0x14076f7ca: jmp    0x14076f6a4
0x14076f7cf: int3
