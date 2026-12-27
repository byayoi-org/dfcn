0x140aaf030: mov    QWORD PTR [rsp+0x10],rbx
0x140aaf035: push   rbp
0x140aaf036: push   rsi
0x140aaf037: push   rdi
0x140aaf038: push   r12
0x140aaf03a: push   r13
0x140aaf03c: push   r14
0x140aaf03e: push   r15
0x140aaf040: sub    rsp,0x100
0x140aaf047: mov    rax,QWORD PTR [rip+0xe14ff2]        # 0x1418c4040
0x140aaf04e: xor    rax,rsp
0x140aaf051: mov    QWORD PTR [rsp+0xf0],rax
0x140aaf059: mov    r15,QWORD PTR [rsp+0x160]
0x140aaf061: lea    rdi,[rcx+0x40]
0x140aaf065: lea    r11,[rcx+0x48]
0x140aaf069: mov    QWORD PTR [rsp+0x28],rdi
0x140aaf06e: lea    rbp,[rcx+0x66]
0x140aaf072: mov    QWORD PTR [rsp+0x80],rdi
0x140aaf07a: lea    r12,[rcx+0x44]
0x140aaf07e: mov    QWORD PTR [rsp+0x20],r9
0x140aaf083: lea    r13,[rcx+0x50]
0x140aaf087: mov    WORD PTR [rsp+0x30],r8w
0x140aaf08d: lea    rsi,[rcx+0x4c]
0x140aaf091: mov    DWORD PTR [rsp+0x44],edx
0x140aaf095: lea    r14,[rcx+0x54]
0x140aaf099: mov    DWORD PTR [rsp+0x50],0x64
0x140aaf0a1: mov    rbx,rcx
0x140aaf0a4: mov    QWORD PTR [rsp+0x48],r11
0x140aaf0a9: add    rcx,0x72
0x140aaf0ad: mov    QWORD PTR [rsp+0x78],r11
0x140aaf0b2: mov    rax,rcx
0x140aaf0b5: mov    QWORD PTR [rsp+0x38],rbp
0x140aaf0ba: mov    edi,0xffffffff
0x140aaf0bf: mov    QWORD PTR [rsp+0x98],rbp
0x140aaf0c7: xor    r9d,r9d
0x140aaf0ca: mov    QWORD PTR [rsp+0x88],r12
0x140aaf0d2: movzx  r10d,r8w
0x140aaf0d6: mov    QWORD PTR [rsp+0x90],r13
0x140aaf0de: mov    QWORD PTR [rsp+0x68],rsi
0x140aaf0e3: mov    QWORD PTR [rsp+0x70],r14
0x140aaf0e8: nop    DWORD PTR [rax+rax*1+0x0]
0x140aaf0f0: mov    QWORD PTR [rsp+0x58],rax
0x140aaf0f5: cmp    r10w,0x8
0x140aaf0fa: je     0x140aaf10b
0x140aaf0fc: mov    QWORD PTR [rsp+0x58],rcx
0x140aaf101: mov    rax,rcx
0x140aaf104: cmp    r10w,0x9
0x140aaf109: jne    0x140aaf114
0x140aaf10b: cmp    BYTE PTR [rax],0x0
0x140aaf10e: jne    0x140aaf298
0x140aaf114: mov    rax,QWORD PTR [rsp+0x68]
0x140aaf119: mov    rsi,QWORD PTR [rsp+0x80]
0x140aaf121: mov    r14,QWORD PTR [rsp+0x88]
0x140aaf129: mov    r13,QWORD PTR [rsp+0x90]
0x140aaf131: mov    rbp,QWORD PTR [rsp+0x98]
0x140aaf139: mov    DWORD PTR [rsi],edi
0x140aaf13b: mov    WORD PTR [rbx+0x5c],r9w
0x140aaf140: mov    DWORD PTR [r14],edi
0x140aaf143: mov    WORD PTR [rbx+0x5e],r9w
0x140aaf148: mov    DWORD PTR [r11],edi
0x140aaf14b: mov    WORD PTR [rbx+0x60],r9w
0x140aaf150: mov    DWORD PTR [rax],edi
0x140aaf152: mov    rax,QWORD PTR [rsp+0x70]
0x140aaf157: mov    WORD PTR [rbx+0x62],r9w
0x140aaf15c: mov    DWORD PTR [r13+0x0],edi
0x140aaf160: mov    WORD PTR [rbx+0x64],r9w
0x140aaf165: mov    DWORD PTR [rax],edi
0x140aaf167: mov    rax,rbx
0x140aaf16a: mov    WORD PTR [rbp+0x0],r9w
0x140aaf16f: mov    DWORD PTR [rbx+0x58],edi
0x140aaf172: mov    WORD PTR [rbx+0x68],r9w
0x140aaf177: mov    DWORD PTR [rbx+0x6c],edi
0x140aaf17a: mov    WORD PTR [rbx+0x70],di
0x140aaf17e: mov    QWORD PTR [rbx+0x10],r9
0x140aaf182: cmp    QWORD PTR [rbx+0x18],0xf
0x140aaf187: jbe    0x140aaf18c
0x140aaf189: mov    rax,QWORD PTR [rbx]
0x140aaf18c: mov    BYTE PTR [rax],0x0
0x140aaf18f: lea    rax,[rbx+0x20]
0x140aaf193: mov    QWORD PTR [rax+0x10],r9
0x140aaf197: cmp    QWORD PTR [rax+0x18],0xf
0x140aaf19c: jbe    0x140aaf1a1
0x140aaf19e: mov    rax,QWORD PTR [rax]
0x140aaf1a1: mov    BYTE PTR [rax],0x0
0x140aaf1a4: lea    rax,[rbx+0x72]
0x140aaf1a8: mov    QWORD PTR [rsp+0x58],rax
0x140aaf1ad: mov    BYTE PTR [rax],0x0
0x140aaf1b0: cmp    edx,0xffffffff
0x140aaf1b3: jne    0x140aaf274
0x140aaf1b9: mov    rax,QWORD PTR [rip+0x1a67440]        # 0x142516600
0x140aaf1c0: mov    edi,r9d
0x140aaf1c3: mov    rcx,QWORD PTR [rip+0x1a6743e]        # 0x142516608
0x140aaf1ca: mov    r8,r9
0x140aaf1cd: nop    DWORD PTR [rax]
0x140aaf1d0: cmp    rax,rcx
0x140aaf1d3: jae    0x140aaf1fa
0x140aaf1d5: mov    rdx,QWORD PTR [rax]
0x140aaf1d8: test   BYTE PTR [rdx+0x68],0x1
0x140aaf1dc: jne    0x140aaf1f1
0x140aaf1de: cmp    r8,0x14
0x140aaf1e2: jge    0x140aaf1f1
0x140aaf1e4: inc    edi
0x140aaf1e6: mov    DWORD PTR [rsp+r8*4+0xa0],r9d
0x140aaf1ee: inc    r8
0x140aaf1f1: add    rax,0x8
0x140aaf1f5: inc    r9d
0x140aaf1f8: jmp    0x140aaf1d0
0x140aaf1fa: test   edi,edi
0x140aaf1fc: jle    0x140aaf265
0x140aaf1fe: cmp    edi,0x1
0x140aaf201: ja     0x140aaf214
0x140aaf203: xor    r9d,r9d
0x140aaf206: mov    eax,r9d
0x140aaf209: cdqe
0x140aaf20b: mov    edx,DWORD PTR [rsp+rax*4+0xa0]
0x140aaf212: jmp    0x140aaf26b
0x140aaf214: call   0x140ed1c30
0x140aaf219: movzx  r10d,WORD PTR [rsp+0x30]
0x140aaf21f: mov    r8d,eax
0x140aaf222: mov    r11,QWORD PTR [rsp+0x78]
0x140aaf227: mov    eax,0x3
0x140aaf22c: mul    r8d
0x140aaf22f: mov    eax,r8d
0x140aaf232: sub    eax,edx
0x140aaf234: shr    eax,1
0x140aaf236: add    eax,edx
0x140aaf238: xor    edx,edx
0x140aaf23a: shr    eax,0x1e
0x140aaf23d: imul   eax,eax,0x7fffffff
0x140aaf243: sub    r8d,eax
0x140aaf246: mov    eax,0x7fffffff
0x140aaf24b: div    edi
0x140aaf24d: xor    edx,edx
0x140aaf24f: lea    ecx,[rax+0x1]
0x140aaf252: mov    eax,r8d
0x140aaf255: div    ecx
0x140aaf257: xor    r9d,r9d
0x140aaf25a: cdqe
0x140aaf25c: mov    edx,DWORD PTR [rsp+rax*4+0xa0]
0x140aaf263: jmp    0x140aaf26b
0x140aaf265: xor    r9d,r9d
0x140aaf268: mov    edx,r9d
0x140aaf26b: mov    rax,QWORD PTR [rsp+0x58]
0x140aaf270: mov    DWORD PTR [rsp+0x44],edx
0x140aaf274: mov    QWORD PTR [rsp+0x28],rsi
0x140aaf279: mov    r12,r14
0x140aaf27c: mov    rsi,QWORD PTR [rsp+0x68]
0x140aaf281: mov    r14,QWORD PTR [rsp+0x70]
0x140aaf286: mov    WORD PTR [rbx+0x70],r10w
0x140aaf28b: mov    DWORD PTR [rbx+0x6c],edx
0x140aaf28e: mov    QWORD PTR [rsp+0x48],r11
0x140aaf293: mov    QWORD PTR [rsp+0x38],rbp
0x140aaf298: cmp    DWORD PTR [rbx+0x6c],0xffffffff
0x140aaf29c: mov    BYTE PTR [rax],0x1
0x140aaf29f: jne    0x140aaf35d
0x140aaf2a5: mov    rax,QWORD PTR [rip+0x1a67354]        # 0x142516600
0x140aaf2ac: mov    edi,r9d
0x140aaf2af: mov    rcx,QWORD PTR [rip+0x1a67352]        # 0x142516608
0x140aaf2b6: mov    r8,r9
0x140aaf2b9: nop    DWORD PTR [rax+0x0]
0x140aaf2c0: cmp    rax,rcx
0x140aaf2c3: jae    0x140aaf2ea
0x140aaf2c5: mov    rdx,QWORD PTR [rax]
0x140aaf2c8: test   BYTE PTR [rdx+0x68],0x1
0x140aaf2cc: jne    0x140aaf2e1
0x140aaf2ce: cmp    r8,0x14
0x140aaf2d2: jge    0x140aaf2e1
0x140aaf2d4: inc    edi
0x140aaf2d6: mov    DWORD PTR [rsp+r8*4+0xa0],r9d
0x140aaf2de: inc    r8
0x140aaf2e1: add    rax,0x8
0x140aaf2e5: inc    r9d
0x140aaf2e8: jmp    0x140aaf2c0
0x140aaf2ea: test   edi,edi
0x140aaf2ec: jle    0x140aaf356
0x140aaf2ee: cmp    edi,0x1
0x140aaf2f1: ja     0x140aaf307
0x140aaf2f3: xor    r9d,r9d
0x140aaf2f6: mov    eax,r9d
0x140aaf2f9: cdqe
0x140aaf2fb: mov    ecx,DWORD PTR [rsp+rax*4+0xa0]
0x140aaf302: mov    DWORD PTR [rbx+0x6c],ecx
0x140aaf305: jmp    0x140aaf35d
0x140aaf307: call   0x140ed1c30
0x140aaf30c: movzx  r10d,WORD PTR [rsp+0x30]
0x140aaf312: mov    r8d,eax
0x140aaf315: mov    eax,0x3
0x140aaf31a: mov    ecx,r8d
0x140aaf31d: mul    r8d
0x140aaf320: mov    eax,0x7fffffff
0x140aaf325: sub    ecx,edx
0x140aaf327: shr    ecx,1
0x140aaf329: add    ecx,edx
0x140aaf32b: xor    edx,edx
0x140aaf32d: div    edi
0x140aaf32f: shr    ecx,0x1e
0x140aaf332: xor    edx,edx
0x140aaf334: imul   ecx,ecx,0x7fffffff
0x140aaf33a: sub    r8d,ecx
0x140aaf33d: lea    ecx,[rax+0x1]
0x140aaf340: mov    eax,r8d
0x140aaf343: div    ecx
0x140aaf345: xor    r9d,r9d
0x140aaf348: cdqe
0x140aaf34a: mov    ecx,DWORD PTR [rsp+rax*4+0xa0]
0x140aaf351: mov    DWORD PTR [rbx+0x6c],ecx
0x140aaf354: jmp    0x140aaf35d
0x140aaf356: xor    r9d,r9d
0x140aaf359: mov    DWORD PTR [rbx+0x6c],r9d
0x140aaf35d: movsx  rax,r10w
0x140aaf361: cmp    eax,0x36
0x140aaf364: ja     0x140aaf704
0x140aaf36a: lea    rdx,[rip+0xffffffffff550c8f]        # 0x140000000
0x140aaf371: movzx  eax,BYTE PTR [rdx+rax*1+0xab07c4]
0x140aaf379: mov    ecx,DWORD PTR [rdx+rax*4+0xab079c]
0x140aaf380: add    rcx,rdx
0x140aaf383: jmp    rcx
0x140aaf385: cmp    r10w,0x9
0x140aaf38a: je     0x140aaf441
0x140aaf390: mov    QWORD PTR [rbx+0x10],r9
0x140aaf394: mov    rax,rbx
0x140aaf397: cmp    QWORD PTR [rbx+0x18],0xf
0x140aaf39c: jbe    0x140aaf3a1
0x140aaf39e: mov    rax,QWORD PTR [rbx]
0x140aaf3a1: mov    rcx,QWORD PTR [rsp+0x20]
0x140aaf3a6: lea    r8,[rsp+0x40]
0x140aaf3ab: mov    r9d,0x2
0x140aaf3b1: mov    BYTE PTR [rax],0x0
0x140aaf3b4: lea    rdx,[rsp+0x60]
0x140aaf3b9: call   0x140d51070
0x140aaf3be: movsxd rax,DWORD PTR [rsp+0x60]
0x140aaf3c3: movsxd rcx,DWORD PTR [rbx+0x6c]
0x140aaf3c7: test   eax,eax
0x140aaf3c9: js     0x140aaf435
0x140aaf3cb: mov    rdx,rax
0x140aaf3ce: mov    rax,QWORD PTR [rip+0x1a67203]        # 0x1425165d8
0x140aaf3d5: sub    rax,QWORD PTR [rip+0x1a671f4]        # 0x1425165d0
0x140aaf3dc: sar    rax,0x3
0x140aaf3e0: cmp    rdx,rax
0x140aaf3e3: jae    0x140aaf435
0x140aaf3e5: test   ecx,ecx
0x140aaf3e7: js     0x140aaf435
0x140aaf3e9: mov    rax,QWORD PTR [rip+0x1a67218]        # 0x142516608
0x140aaf3f0: mov    r8,QWORD PTR [rip+0x1a67209]        # 0x142516600
0x140aaf3f7: sub    rax,r8
0x140aaf3fa: sar    rax,0x3
0x140aaf3fe: cmp    rcx,rax
0x140aaf401: jae    0x140aaf435
0x140aaf403: mov    rax,QWORD PTR [r8+rcx*8]
0x140aaf407: mov    r8,QWORD PTR [rax+0x50]
0x140aaf40b: mov    rcx,QWORD PTR [rax+0x58]
0x140aaf40f: sub    rcx,r8
0x140aaf412: sar    rcx,0x3
0x140aaf416: cmp    rcx,rdx
0x140aaf419: jb     0x140aaf435
0x140aaf41b: mov    rdx,QWORD PTR [r8+rdx*8]
0x140aaf41f: cmp    QWORD PTR [rdx+0x18],0xf
0x140aaf424: mov    r8,QWORD PTR [rdx+0x10]
0x140aaf428: jbe    0x140aaf42d
0x140aaf42a: mov    rdx,QWORD PTR [rdx]
0x140aaf42d: mov    rcx,rbx
0x140aaf430: call   0x140070fd0
0x140aaf435: cmp    WORD PTR [rsp+0x30],0xa
0x140aaf43b: je     0x140aaf704
0x140aaf441: call   0x140ed1c30
0x140aaf446: mov    r8d,eax
0x140aaf449: mov    eax,0x3
0x140aaf44e: mul    r8d
0x140aaf451: mov    ecx,r8d
0x140aaf454: sub    ecx,edx
0x140aaf456: shr    ecx,1
0x140aaf458: add    ecx,edx
0x140aaf45a: shr    ecx,0x1e
0x140aaf45d: imul   ecx,ecx,0x7fffffff
0x140aaf463: sub    r8d,ecx
0x140aaf466: shr    r8d,0x1e
0x140aaf46a: test   r8d,r8d
0x140aaf46d: je     0x140aaf4b4
0x140aaf46f: cmp    r8d,0x1
0x140aaf473: jne    0x140aaf704
0x140aaf479: lea    rdi,[rbx+0x40]
0x140aaf47d: xor    r9d,r9d
0x140aaf480: mov    rdx,rdi
0x140aaf483: mov    QWORD PTR [rsp+0x28],rdi
0x140aaf488: lea    r8,[rbx+0x5c]
0x140aaf48c: mov    rcx,r15
0x140aaf48f: call   0x140d51070
0x140aaf494: mov    rcx,QWORD PTR [rsp+0x20]
0x140aaf499: lea    r12,[rbx+0x44]
0x140aaf49d: mov    rdx,r12
0x140aaf4a0: lea    r8,[rbx+0x5e]
0x140aaf4a4: mov    r9d,0x1
0x140aaf4aa: call   0x140d51070
0x140aaf4af: jmp    0x140aaf709
0x140aaf4b4: mov    rcx,QWORD PTR [rsp+0x20]
0x140aaf4b9: lea    rdi,[rbx+0x40]
0x140aaf4bd: mov    rdx,rdi
0x140aaf4c0: mov    QWORD PTR [rsp+0x28],rdi
0x140aaf4c5: lea    r8,[rbx+0x5c]
0x140aaf4c9: xor    r9d,r9d
0x140aaf4cc: call   0x140d51070
0x140aaf4d1: lea    r12,[rbx+0x44]
0x140aaf4d5: mov    r9d,0x1
0x140aaf4db: mov    rdx,r12
0x140aaf4de: lea    r8,[rbx+0x5e]
0x140aaf4e2: mov    rcx,r15
0x140aaf4e5: call   0x140d51070
0x140aaf4ea: jmp    0x140aaf709
0x140aaf4ef: call   0x140ed1c30
0x140aaf4f4: mov    ebp,eax
0x140aaf4f6: lea    r8,[rbx+0x66]
0x140aaf4fa: mov    ecx,ebp
0x140aaf4fc: mov    eax,0x3
0x140aaf501: mul    ebp
0x140aaf503: mov    r9d,0x2
0x140aaf509: sub    ecx,edx
0x140aaf50b: shr    ecx,1
0x140aaf50d: add    ecx,edx
0x140aaf50f: lea    rdx,[rbx+0x54]
0x140aaf513: shr    ecx,0x1e
0x140aaf516: imul   ecx,ecx,0x7fffffff
0x140aaf51c: sub    ebp,ecx
0x140aaf51e: mov    rcx,QWORD PTR [rsp+0x20]
0x140aaf523: shr    ebp,0x1e
0x140aaf526: test   bpl,bpl
0x140aaf529: cmove  rcx,r15
0x140aaf52d: call   0x140d51070
0x140aaf532: call   0x140ed1c30
0x140aaf537: mov    r8d,eax
0x140aaf53a: mov    eax,0x3
0x140aaf53f: mul    r8d
0x140aaf542: mov    ecx,r8d
0x140aaf545: mov    eax,0xbfffffff
0x140aaf54a: sub    ecx,edx
0x140aaf54c: shr    ecx,1
0x140aaf54e: add    ecx,edx
0x140aaf550: shr    ecx,0x1e
0x140aaf553: imul   ecx,ecx,0x7fffffff
0x140aaf559: sub    r8d,ecx
0x140aaf55c: mul    r8d
0x140aaf55f: mov    edi,edx
0x140aaf561: shr    edi,0x1d
0x140aaf564: call   0x140ed1c30
0x140aaf569: mov    r8d,eax
0x140aaf56c: mov    eax,0x3
0x140aaf571: mul    r8d
0x140aaf574: mov    ecx,r8d
0x140aaf577: sub    ecx,edx
0x140aaf579: shr    ecx,1
0x140aaf57b: add    ecx,edx
0x140aaf57d: shr    ecx,0x1e
0x140aaf580: imul   ecx,ecx,0x7fffffff
0x140aaf586: sub    r8d,ecx
0x140aaf589: cmp    r8d,0x28f5c29
0x140aaf590: jb     0x140aaf5b6
0x140aaf592: call   0x140ed1c30
0x140aaf597: mov    edi,eax
0x140aaf599: mov    eax,0x3
0x140aaf59e: mul    edi
0x140aaf5a0: mov    eax,edi
0x140aaf5a2: sub    eax,edx
0x140aaf5a4: shr    eax,1
0x140aaf5a6: add    eax,edx
0x140aaf5a8: shr    eax,0x1e
0x140aaf5ab: imul   eax,eax,0x7fffffff
0x140aaf5b1: sub    edi,eax
0x140aaf5b3: shr    edi,0x1e
0x140aaf5b6: test   edi,edi
0x140aaf5b8: je     0x140aafa31
0x140aaf5be: cmp    edi,0x1
0x140aaf5c1: jne    0x140aaf5c8
0x140aaf5c3: sub    dil,bpl
0x140aaf5c6: jmp    0x140aaf61e
0x140aaf5c8: cmp    edi,0x2
0x140aaf5cb: jne    0x140aaf684
0x140aaf5d1: call   0x140ed1c30
0x140aaf5d6: mov    r8d,eax
0x140aaf5d9: mov    r9d,0x5
0x140aaf5df: mov    ecx,r8d
0x140aaf5e2: mov    eax,0x3
0x140aaf5e7: mul    r8d
0x140aaf5ea: sub    ecx,edx
0x140aaf5ec: shr    ecx,1
0x140aaf5ee: add    ecx,edx
0x140aaf5f0: lea    rdx,[rbx+0x58]
0x140aaf5f4: shr    ecx,0x1e
0x140aaf5f7: imul   ecx,ecx,0x7fffffff
0x140aaf5fd: sub    r8d,ecx
0x140aaf600: mov    rcx,r15
0x140aaf603: shr    r8d,0x1e
0x140aaf607: movzx  edi,r8b
0x140aaf60b: lea    r8,[rbx+0x68]
0x140aaf60f: test   bpl,bpl
0x140aaf612: jne    0x140aaf619
0x140aaf614: mov    rcx,QWORD PTR [rsp+0x20]
0x140aaf619: call   0x140d51070
0x140aaf61e: mov    rcx,QWORD PTR [rsp+0x20]
0x140aaf623: lea    r8,[rbx+0x60]
0x140aaf627: test   dil,dil
0x140aaf62a: lea    rdx,[rbx+0x48]
0x140aaf62e: mov    r9d,0x3
0x140aaf634: cmove  rcx,r15
0x140aaf638: call   0x140d51070
0x140aaf63d: call   0x140ed1c30
0x140aaf642: mov    r8d,eax
0x140aaf645: mov    eax,0x3
0x140aaf64a: mul    r8d
0x140aaf64d: mov    ecx,r8d
0x140aaf650: sub    ecx,edx
0x140aaf652: shr    ecx,1
0x140aaf654: add    ecx,edx
0x140aaf656: shr    ecx,0x1e
0x140aaf659: imul   ecx,ecx,0x7fffffff
0x140aaf65f: sub    r8d,ecx
0x140aaf662: cmp    r8d,0x147ae15
0x140aaf669: jae    0x140aaf684
0x140aaf66b: lea    rsi,[rbx+0x4c]
0x140aaf66f: mov    r9d,0x3
0x140aaf675: mov    rdx,rsi
0x140aaf678: lea    r8,[rbx+0x62]
0x140aaf67c: mov    rcx,r15
0x140aaf67f: call   0x140d51070
0x140aaf684: mov    rdi,QWORD PTR [rsp+0x20]
0x140aaf689: call   0x140ed1c30
0x140aaf68e: mov    r8d,eax
0x140aaf691: mov    eax,0x3
0x140aaf696: mul    r8d
0x140aaf699: mov    ecx,r8d
0x140aaf69c: sub    ecx,edx
0x140aaf69e: shr    ecx,1
0x140aaf6a0: add    ecx,edx
0x140aaf6a2: shr    ecx,0x1e
0x140aaf6a5: imul   ecx,ecx,0x7fffffff
0x140aaf6ab: sub    r8d,ecx
0x140aaf6ae: cmp    r8d,0x147ae15
0x140aaf6b5: jae    0x140aaf6ff
0x140aaf6b7: call   0x140ed1c30
0x140aaf6bc: mov    r9d,eax
0x140aaf6bf: lea    r8,[rbx+0x64]
0x140aaf6c3: mov    ecx,r9d
0x140aaf6c6: mov    eax,0x3
0x140aaf6cb: mul    r9d
0x140aaf6ce: sub    ecx,edx
0x140aaf6d0: shr    ecx,1
0x140aaf6d2: add    ecx,edx
0x140aaf6d4: lea    rdx,[rbx+0x50]
0x140aaf6d8: shr    ecx,0x1e
0x140aaf6db: imul   eax,ecx,0x7fffffff
0x140aaf6e1: sub    r9d,eax
0x140aaf6e4: cmp    r9d,0x40000000
0x140aaf6eb: mov    r9d,0x4
0x140aaf6f1: jb     0x140aaf90a
0x140aaf6f7: mov    rcx,rdi
0x140aaf6fa: call   0x140d51070
0x140aaf6ff: mov    rbp,QWORD PTR [rsp+0x38]
0x140aaf704: mov    rdi,QWORD PTR [rsp+0x28]
0x140aaf709: mov    r11,QWORD PTR [rsp+0x48]
0x140aaf70e: movsxd r9,DWORD PTR [r11]
0x140aaf711: mov    r8d,r9d
0x140aaf714: cmp    r9d,0xffffffff
0x140aaf718: je     0x140aaf763
0x140aaf71a: movsxd r10,DWORD PTR [rbx+0x4c]
0x140aaf71e: lea    rsi,[rbx+0x4c]
0x140aaf722: cmp    r10d,0xffffffff
0x140aaf726: je     0x140aaf763
0x140aaf728: mov    rcx,QWORD PTR [rip+0x1a66ea1]        # 0x1425165d0
0x140aaf72f: mov    rdx,QWORD PTR [rcx+r10*8]
0x140aaf733: mov    rcx,QWORD PTR [rcx+r9*8]
0x140aaf737: movzx  eax,BYTE PTR [rdx+0x140]
0x140aaf73e: cmp    BYTE PTR [rcx+0x140],al
0x140aaf744: jge    0x140aaf763
0x140aaf746: movzx  ecx,WORD PTR [rbx+0x60]
0x140aaf74a: lea    rsi,[rbx+0x4c]
0x140aaf74e: movzx  eax,WORD PTR [rbx+0x62]
0x140aaf752: mov    r8d,r10d
0x140aaf755: mov    WORD PTR [rbx+0x60],ax
0x140aaf759: mov    DWORD PTR [rsi],r9d
0x140aaf75c: mov    WORD PTR [rbx+0x62],cx
0x140aaf760: mov    DWORD PTR [r11],r10d
0x140aaf763: xor    al,al
0x140aaf765: mov    r10d,0x1
0x140aaf76b: cmp    WORD PTR [rbp+0x0],r10w
0x140aaf770: jne    0x140aaf77e
0x140aaf772: cmp    WORD PTR [rbx+0x68],r10w
0x140aaf777: movzx  eax,al
0x140aaf77a: cmove  eax,r10d
0x140aaf77e: mov    ecx,DWORD PTR [rdi]
0x140aaf780: cmp    ecx,0xffffffff
0x140aaf783: je     0x140aaf7dd
0x140aaf785: lea    r12,[rbx+0x44]
0x140aaf789: mov    edx,ecx
0x140aaf78b: cmp    ecx,DWORD PTR [r12]
0x140aaf78f: jne    0x140aaf796
0x140aaf791: mov    edx,DWORD PTR [rbx+0x40]
0x140aaf794: mov    al,0x1
0x140aaf796: mov    r9d,ecx
0x140aaf799: cmp    ecx,DWORD PTR [rbx+0x58]
0x140aaf79c: jne    0x140aaf7a3
0x140aaf79e: mov    al,0x1
0x140aaf7a0: mov    r9d,edx
0x140aaf7a3: lea    r13,[rbx+0x50]
0x140aaf7a7: mov    edx,ecx
0x140aaf7a9: cmp    ecx,DWORD PTR [r13+0x0]
0x140aaf7ad: jne    0x140aaf7b4
0x140aaf7af: mov    al,0x1
0x140aaf7b1: mov    edx,r9d
0x140aaf7b4: mov    r9d,ecx
0x140aaf7b7: cmp    ecx,r8d
0x140aaf7ba: jne    0x140aaf7c1
0x140aaf7bc: mov    al,0x1
0x140aaf7be: mov    r9d,edx
0x140aaf7c1: cmp    ecx,DWORD PTR [rbx+0x4c]
0x140aaf7c4: lea    rsi,[rbx+0x4c]
0x140aaf7c8: jne    0x140aaf7cf
0x140aaf7ca: mov    al,0x1
0x140aaf7cc: mov    ecx,r9d
0x140aaf7cf: cmp    ecx,DWORD PTR [rbx+0x54]
0x140aaf7d2: lea    r14,[rbx+0x54]
0x140aaf7d6: movzx  eax,al
0x140aaf7d9: cmove  eax,r10d
0x140aaf7dd: mov    edx,DWORD PTR [r12]
0x140aaf7e1: cmp    edx,0xffffffff
0x140aaf7e4: je     0x140aaf81e
0x140aaf7e6: cmp    edx,DWORD PTR [rbx+0x58]
0x140aaf7e9: lea    r13,[rbx+0x50]
0x140aaf7ed: lea    rsi,[rbx+0x4c]
0x140aaf7f1: cmove  eax,r10d
0x140aaf7f5: lea    r14,[rbx+0x54]
0x140aaf7f9: cmp    edx,DWORD PTR [r13+0x0]
0x140aaf7fd: cmove  eax,r10d
0x140aaf801: cmp    edx,r8d
0x140aaf804: movzx  ecx,al
0x140aaf807: cmove  ecx,r10d
0x140aaf80b: cmp    edx,DWORD PTR [rsi]
0x140aaf80d: movzx  eax,cl
0x140aaf810: cmove  eax,r10d
0x140aaf814: cmp    edx,DWORD PTR [r14]
0x140aaf817: movzx  eax,al
0x140aaf81a: cmove  eax,r10d
0x140aaf81e: mov    edx,DWORD PTR [r13+0x0]
0x140aaf822: cmp    edx,0xffffffff
0x140aaf825: je     0x140aaf853
0x140aaf827: cmp    edx,DWORD PTR [rbx+0x58]
0x140aaf82a: lea    rsi,[rbx+0x4c]
0x140aaf82e: lea    r14,[rbx+0x54]
0x140aaf832: cmove  eax,r10d
0x140aaf836: cmp    edx,r8d
0x140aaf839: movzx  ecx,al
0x140aaf83c: cmove  ecx,r10d
0x140aaf840: cmp    edx,DWORD PTR [rsi]
0x140aaf842: movzx  eax,cl
0x140aaf845: cmove  eax,r10d
0x140aaf849: cmp    edx,DWORD PTR [r14]
0x140aaf84c: movzx  eax,al
0x140aaf84f: cmove  eax,r10d
0x140aaf853: cmp    r8d,0xffffffff
0x140aaf857: je     0x140aaf87d
0x140aaf859: cmp    r8d,DWORD PTR [rbx+0x58]
0x140aaf85d: lea    rsi,[rbx+0x4c]
0x140aaf861: lea    r14,[rbx+0x54]
0x140aaf865: cmove  eax,r10d
0x140aaf869: cmp    r8d,DWORD PTR [rsi]
0x140aaf86c: movzx  ecx,al
0x140aaf86f: cmove  ecx,r10d
0x140aaf873: cmp    r8d,DWORD PTR [r14]
0x140aaf876: movzx  eax,cl
0x140aaf879: cmove  eax,r10d
0x140aaf87d: mov    ecx,DWORD PTR [rsi]
0x140aaf87f: cmp    ecx,0xffffffff
0x140aaf882: je     0x140aaf899
0x140aaf884: cmp    ecx,DWORD PTR [rbx+0x58]
0x140aaf887: lea    r14,[rbx+0x54]
0x140aaf88b: cmove  eax,r10d
0x140aaf88f: cmp    ecx,DWORD PTR [r14]
0x140aaf892: movzx  eax,al
0x140aaf895: cmove  eax,r10d
0x140aaf899: mov    ecx,DWORD PTR [r14]
0x140aaf89c: cmp    ecx,0xffffffff
0x140aaf89f: je     0x140aaf8a6
0x140aaf8a1: cmp    ecx,DWORD PTR [rbx+0x58]
0x140aaf8a4: je     0x140aaf8aa
0x140aaf8a6: test   al,al
0x140aaf8a8: je     0x140aaf8df
0x140aaf8aa: mov    ecx,DWORD PTR [rsp+0x50]
0x140aaf8ae: mov    edi,0xffffffff
0x140aaf8b3: mov    rax,QWORD PTR [rsp+0x58]
0x140aaf8b8: dec    ecx
0x140aaf8ba: mov    edx,DWORD PTR [rsp+0x44]
0x140aaf8be: test   ecx,ecx
0x140aaf8c0: movzx  r10d,WORD PTR [rsp+0x30]
0x140aaf8c6: mov    r9d,0x0
0x140aaf8cc: mov    r11,QWORD PTR [rsp+0x78]
0x140aaf8d1: mov    DWORD PTR [rsp+0x50],ecx
0x140aaf8d5: lea    rcx,[rbx+0x72]
0x140aaf8d9: jg     0x140aaf0f0
0x140aaf8df: mov    rcx,QWORD PTR [rsp+0xf0]
0x140aaf8e7: xor    rcx,rsp
0x140aaf8ea: call   0x1415575d0
0x140aaf8ef: mov    rbx,QWORD PTR [rsp+0x148]
0x140aaf8f7: add    rsp,0x100
0x140aaf8fe: pop    r15
0x140aaf900: pop    r14
0x140aaf902: pop    r13
0x140aaf904: pop    r12
0x140aaf906: pop    rdi
0x140aaf907: pop    rsi
0x140aaf908: pop    rbp
0x140aaf909: ret
0x140aaf90a: mov    rcx,r15
0x140aaf90d: jmp    0x140aaf6fa
0x140aaf912: call   0x140ed1c30
0x140aaf917: mov    r8d,eax
0x140aaf91a: mov    eax,0x3
0x140aaf91f: mul    r8d
0x140aaf922: mov    ecx,r8d
0x140aaf925: sub    ecx,edx
0x140aaf927: shr    ecx,1
0x140aaf929: add    ecx,edx
0x140aaf92b: shr    ecx,0x1e
0x140aaf92e: imul   ecx,ecx,0x7fffffff
0x140aaf934: sub    r8d,ecx
0x140aaf937: cmp    r8d,0x2aaaaaab
0x140aaf93e: jae    0x140aaf962
0x140aaf940: mov    rcx,QWORD PTR [rsp+0x20]
0x140aaf945: lea    rdx,[rbx+0x48]
0x140aaf949: lea    r8,[rbx+0x60]
0x140aaf94d: mov    QWORD PTR [rsp+0x48],rdx
0x140aaf952: mov    r9d,0x3
0x140aaf958: call   0x140d51070
0x140aaf95d: jmp    0x140aaf704
0x140aaf962: call   0x140ed1c30
0x140aaf967: mov    ebp,eax
0x140aaf969: lea    r8,[rbx+0x66]
0x140aaf96d: mov    ecx,ebp
0x140aaf96f: mov    eax,0x3
0x140aaf974: mul    ebp
0x140aaf976: mov    r9d,0x2
0x140aaf97c: sub    ecx,edx
0x140aaf97e: shr    ecx,1
0x140aaf980: add    ecx,edx
0x140aaf982: lea    rdx,[rbx+0x54]
0x140aaf986: shr    ecx,0x1e
0x140aaf989: imul   ecx,ecx,0x7fffffff
0x140aaf98f: sub    ebp,ecx
0x140aaf991: mov    rcx,QWORD PTR [rsp+0x20]
0x140aaf996: shr    ebp,0x1e
0x140aaf999: test   bpl,bpl
0x140aaf99c: cmove  rcx,r15
0x140aaf9a0: call   0x140d51070
0x140aaf9a5: call   0x140ed1c30
0x140aaf9aa: mov    r8d,eax
0x140aaf9ad: mov    eax,0x3
0x140aaf9b2: mul    r8d
0x140aaf9b5: mov    ecx,r8d
0x140aaf9b8: mov    eax,0xbfffffff
0x140aaf9bd: sub    ecx,edx
0x140aaf9bf: shr    ecx,1
0x140aaf9c1: add    ecx,edx
0x140aaf9c3: shr    ecx,0x1e
0x140aaf9c6: imul   ecx,ecx,0x7fffffff
0x140aaf9cc: sub    r8d,ecx
0x140aaf9cf: mul    r8d
0x140aaf9d2: mov    edi,edx
0x140aaf9d4: shr    edi,0x1d
0x140aaf9d7: call   0x140ed1c30
0x140aaf9dc: mov    r8d,eax
0x140aaf9df: mov    eax,0x3
0x140aaf9e4: mul    r8d
0x140aaf9e7: mov    ecx,r8d
0x140aaf9ea: sub    ecx,edx
0x140aaf9ec: shr    ecx,1
0x140aaf9ee: add    ecx,edx
0x140aaf9f0: shr    ecx,0x1e
0x140aaf9f3: imul   ecx,ecx,0x7fffffff
0x140aaf9f9: sub    r8d,ecx
0x140aaf9fc: cmp    r8d,0x28f5c29
0x140aafa03: jb     0x140aafa29
0x140aafa05: call   0x140ed1c30
0x140aafa0a: mov    edi,eax
0x140aafa0c: mov    eax,0x3
0x140aafa11: mul    edi
0x140aafa13: mov    eax,edi
0x140aafa15: sub    eax,edx
0x140aafa17: shr    eax,1
0x140aafa19: add    eax,edx
0x140aafa1b: shr    eax,0x1e
0x140aafa1e: imul   eax,eax,0x7fffffff
0x140aafa24: sub    edi,eax
0x140aafa26: shr    edi,0x1e
0x140aafa29: test   edi,edi
0x140aafa2b: jne    0x140aaf5be
0x140aafa31: lea    r8,[rbx+0x68]
0x140aafa35: mov    r9d,0x5
0x140aafa3b: lea    rdx,[rbx+0x58]
0x140aafa3f: test   bpl,bpl
0x140aafa42: jne    0x140aaf67c
0x140aafa48: mov    rdi,QWORD PTR [rsp+0x20]
0x140aafa4d: mov    rcx,rdi
0x140aafa50: call   0x140d51070
0x140aafa55: jmp    0x140aaf689
0x140aafa5a: call   0x140ed1c30
0x140aafa5f: mov    r8d,eax
0x140aafa62: mov    eax,0x3
0x140aafa67: mul    r8d
0x140aafa6a: mov    ecx,r8d
0x140aafa6d: mov    eax,0xbfffffff
0x140aafa72: sub    ecx,edx
0x140aafa74: shr    ecx,1
0x140aafa76: add    ecx,edx
0x140aafa78: shr    ecx,0x1e
0x140aafa7b: imul   ecx,ecx,0x7fffffff
0x140aafa81: sub    r8d,ecx
0x140aafa84: mul    r8d
0x140aafa87: mov    edi,edx
0x140aafa89: shr    edi,0x1d
0x140aafa8c: cmp    edi,0x1
0x140aafa8f: ja     0x140aafac9
0x140aafa91: lea    rdx,[rbx+0x40]
0x140aafa95: xor    r9d,r9d
0x140aafa98: lea    r8,[rbx+0x5c]
0x140aafa9c: mov    QWORD PTR [rsp+0x28],rdx
0x140aafaa1: mov    rcx,r15
0x140aafaa4: call   0x140d51070
0x140aafaa9: mov    rcx,QWORD PTR [rsp+0x20]
0x140aafaae: lea    r12,[rbx+0x44]
0x140aafab2: mov    rdx,r12
0x140aafab5: lea    r8,[rbx+0x5e]
0x140aafab9: mov    r9d,0x1
0x140aafabf: call   0x140d51070
0x140aafac4: cmp    edi,0x1
0x140aafac7: je     0x140aafad2
0x140aafac9: cmp    edi,0x2
0x140aafacc: jne    0x140aaf704
0x140aafad2: call   0x140ed1c30
0x140aafad7: mov    r8d,eax
0x140aafada: mov    r9d,0x2
0x140aafae0: mov    ecx,r8d
0x140aafae3: mov    eax,0x3
0x140aafae8: mul    r8d
0x140aafaeb: sub    ecx,edx
0x140aafaed: shr    ecx,1
0x140aafaef: add    ecx,edx
0x140aafaf1: lea    rdx,[rbx+0x54]
0x140aafaf5: shr    ecx,0x1e
0x140aafaf8: imul   ecx,ecx,0x7fffffff
0x140aafafe: sub    r8d,ecx
0x140aafb01: mov    ecx,0x1
0x140aafb06: shr    r8d,0x1e
0x140aafb0a: movzx  eax,r8b
0x140aafb0e: cmp    edi,0x2
0x140aafb11: lea    r8,[rbx+0x66]
0x140aafb15: cmove  eax,ecx
0x140aafb18: mov    rcx,QWORD PTR [rsp+0x20]
0x140aafb1d: test   al,al
0x140aafb1f: cmove  rcx,r15
0x140aafb23: call   0x140d51070
0x140aafb28: call   0x140ed1c30
0x140aafb2d: mov    r8d,eax
0x140aafb30: mov    eax,0x3
0x140aafb35: mul    r8d
0x140aafb38: mov    ecx,r8d
0x140aafb3b: mov    eax,0xbfffffff
0x140aafb40: sub    ecx,edx
0x140aafb42: shr    ecx,1
0x140aafb44: add    ecx,edx
0x140aafb46: shr    ecx,0x1e
0x140aafb49: imul   ecx,ecx,0x7fffffff
0x140aafb4f: sub    r8d,ecx
0x140aafb52: mul    r8d
0x140aafb55: mov    edi,edx
0x140aafb57: shr    edi,0x1d
0x140aafb5a: call   0x140ed1c30
0x140aafb5f: mov    r8d,eax
0x140aafb62: mov    eax,0x3
0x140aafb67: mul    r8d
0x140aafb6a: mov    ecx,r8d
0x140aafb6d: sub    ecx,edx
0x140aafb6f: shr    ecx,1
0x140aafb71: add    ecx,edx
0x140aafb73: shr    ecx,0x1e
0x140aafb76: imul   ecx,ecx,0x7fffffff
0x140aafb7c: sub    r8d,ecx
0x140aafb7f: cmp    r8d,0x28f5c29
0x140aafb86: jb     0x140aafbac
0x140aafb88: call   0x140ed1c30
0x140aafb8d: mov    edi,eax
0x140aafb8f: mov    eax,0x3
0x140aafb94: mul    edi
0x140aafb96: mov    eax,edi
0x140aafb98: sub    eax,edx
0x140aafb9a: shr    eax,1
0x140aafb9c: add    eax,edx
0x140aafb9e: shr    eax,0x1e
0x140aafba1: imul   eax,eax,0x7fffffff
0x140aafba7: sub    edi,eax
0x140aafba9: shr    edi,0x1e
0x140aafbac: test   edi,edi
0x140aafbae: jne    0x140aafbc0
0x140aafbb0: lea    r8,[rbx+0x68]
0x140aafbb4: mov    r9d,0x5
0x140aafbba: lea    rdx,[rbx+0x58]
0x140aafbbe: jmp    0x140aafc3c
0x140aafbc0: cmp    edi,0x2
0x140aafbc3: jne    0x140aafbdd
0x140aafbc5: lea    r8,[rbx+0x68]
0x140aafbc9: mov    r9d,0x5
0x140aafbcf: lea    rdx,[rbx+0x58]
0x140aafbd3: mov    rcx,r15
0x140aafbd6: call   0x140d51070
0x140aafbdb: jmp    0x140aafbe2
0x140aafbdd: cmp    edi,0x1
0x140aafbe0: jne    0x140aafc44
0x140aafbe2: lea    rdx,[rbx+0x48]
0x140aafbe6: mov    r9d,0x3
0x140aafbec: lea    r8,[rbx+0x60]
0x140aafbf0: mov    QWORD PTR [rsp+0x48],rdx
0x140aafbf5: mov    rcx,r15
0x140aafbf8: call   0x140d51070
0x140aafbfd: call   0x140ed1c30
0x140aafc02: mov    r8d,eax
0x140aafc05: mov    eax,0x3
0x140aafc0a: mul    r8d
0x140aafc0d: mov    ecx,r8d
0x140aafc10: sub    ecx,edx
0x140aafc12: shr    ecx,1
0x140aafc14: add    ecx,edx
0x140aafc16: shr    ecx,0x1e
0x140aafc19: imul   ecx,ecx,0x7fffffff
0x140aafc1f: sub    r8d,ecx
0x140aafc22: cmp    r8d,0x147ae15
0x140aafc29: jae    0x140aafc44
0x140aafc2b: lea    rsi,[rbx+0x4c]
0x140aafc2f: mov    r9d,0x3
0x140aafc35: mov    rdx,rsi
0x140aafc38: lea    r8,[rbx+0x62]
0x140aafc3c: mov    rcx,r15
0x140aafc3f: call   0x140d51070
0x140aafc44: call   0x140ed1c30
0x140aafc49: mov    r8d,eax
0x140aafc4c: mov    eax,0x3
0x140aafc51: mul    r8d
0x140aafc54: mov    ecx,r8d
0x140aafc57: sub    ecx,edx
0x140aafc59: shr    ecx,1
0x140aafc5b: add    ecx,edx
0x140aafc5d: shr    ecx,0x1e
0x140aafc60: imul   ecx,ecx,0x7fffffff
0x140aafc66: sub    r8d,ecx
0x140aafc69: cmp    r8d,0x147ae15
0x140aafc70: jae    0x140aaf704
0x140aafc76: lea    r13,[rbx+0x50]
0x140aafc7a: mov    r9d,0x4
0x140aafc80: mov    rdx,r13
0x140aafc83: lea    r8,[rbx+0x64]
0x140aafc87: mov    rcx,r15
0x140aafc8a: call   0x140d51070
0x140aafc8f: jmp    0x140aaf704
0x140aafc94: call   0x140ed1c30
0x140aafc99: mov    r8d,eax
0x140aafc9c: mov    eax,0x3
0x140aafca1: mul    r8d
0x140aafca4: mov    ecx,r8d
0x140aafca7: mov    eax,0xbfffffff
0x140aafcac: sub    ecx,edx
0x140aafcae: shr    ecx,1
0x140aafcb0: add    ecx,edx
0x140aafcb2: shr    ecx,0x1e
0x140aafcb5: imul   ecx,ecx,0x7fffffff
0x140aafcbb: sub    r8d,ecx
0x140aafcbe: mul    r8d
0x140aafcc1: mov    edi,edx
0x140aafcc3: shr    edi,0x1d
0x140aafcc6: cmp    edi,0x1
0x140aafcc9: ja     0x140aafd5e
0x140aafccf: call   0x140ed1c30
0x140aafcd4: mov    r8d,eax
0x140aafcd7: mov    eax,0x3
0x140aafcdc: mul    r8d
0x140aafcdf: mov    ecx,r8d
0x140aafce2: sub    ecx,edx
0x140aafce4: shr    ecx,1
0x140aafce6: add    ecx,edx
0x140aafce8: shr    ecx,0x1e
0x140aafceb: imul   ecx,ecx,0x7fffffff
0x140aafcf1: sub    r8d,ecx
0x140aafcf4: shr    r8d,0x1e
0x140aafcf8: test   r8d,r8d
0x140aafcfb: je     0x140aafd22
0x140aafcfd: cmp    r8d,0x1
0x140aafd01: jne    0x140aafd55
0x140aafd03: lea    rdx,[rbx+0x40]
0x140aafd07: xor    r9d,r9d
0x140aafd0a: lea    r8,[rbx+0x5c]
0x140aafd0e: mov    QWORD PTR [rsp+0x28],rdx
0x140aafd13: mov    rcx,r15
0x140aafd16: call   0x140d51070
0x140aafd1b: mov    rcx,QWORD PTR [rsp+0x20]
0x140aafd20: jmp    0x140aafd3f
0x140aafd22: mov    rcx,QWORD PTR [rsp+0x20]
0x140aafd27: lea    rdx,[rbx+0x40]
0x140aafd2b: lea    r8,[rbx+0x5c]
0x140aafd2f: mov    QWORD PTR [rsp+0x28],rdx
0x140aafd34: xor    r9d,r9d
0x140aafd37: call   0x140d51070
0x140aafd3c: mov    rcx,r15
0x140aafd3f: lea    r12,[rbx+0x44]
0x140aafd43: mov    r9d,0x1
0x140aafd49: mov    rdx,r12
0x140aafd4c: lea    r8,[rbx+0x5e]
0x140aafd50: call   0x140d51070
0x140aafd55: cmp    edi,0x1
0x140aafd58: je     0x140aaf962
0x140aafd5e: cmp    edi,0x2
0x140aafd61: jne    0x140aaf704
0x140aafd67: jmp    0x140aaf962
0x140aafd6c: mov    rcx,QWORD PTR [rsp+0x20]
0x140aafd71: lea    r14,[rbx+0x54]
0x140aafd75: mov    rdx,r14
0x140aafd78: lea    r8,[rbx+0x66]
0x140aafd7c: mov    r9d,0x2
0x140aafd82: call   0x140d51070
0x140aafd87: call   0x140ed1c30
0x140aafd8c: mov    r8d,eax
0x140aafd8f: mov    eax,0x3
0x140aafd94: mul    r8d
0x140aafd97: mov    ecx,r8d
0x140aafd9a: mov    eax,0xbfffffff
0x140aafd9f: sub    ecx,edx
0x140aafda1: shr    ecx,1
0x140aafda3: add    ecx,edx
0x140aafda5: shr    ecx,0x1e
0x140aafda8: imul   ecx,ecx,0x7fffffff
0x140aafdae: sub    r8d,ecx
0x140aafdb1: mul    r8d
0x140aafdb4: mov    edi,edx
0x140aafdb6: shr    edi,0x1d
0x140aafdb9: call   0x140ed1c30
0x140aafdbe: mov    r8d,eax
0x140aafdc1: mov    eax,0x3
0x140aafdc6: mul    r8d
0x140aafdc9: mov    ecx,r8d
0x140aafdcc: sub    ecx,edx
0x140aafdce: shr    ecx,1
0x140aafdd0: add    ecx,edx
0x140aafdd2: shr    ecx,0x1e
0x140aafdd5: imul   ecx,ecx,0x7fffffff
0x140aafddb: sub    r8d,ecx
0x140aafdde: cmp    r8d,0x28f5c29
0x140aafde5: jb     0x140aafe0b
0x140aafde7: call   0x140ed1c30
0x140aafdec: mov    edi,eax
0x140aafdee: mov    eax,0x3
0x140aafdf3: mul    edi
0x140aafdf5: mov    eax,edi
0x140aafdf7: sub    eax,edx
0x140aafdf9: shr    eax,1
0x140aafdfb: add    eax,edx
0x140aafdfd: shr    eax,0x1e
0x140aafe00: imul   eax,eax,0x7fffffff
0x140aafe06: sub    edi,eax
0x140aafe08: shr    edi,0x1e
0x140aafe0b: test   edi,edi
0x140aafe0d: jne    0x140aafe1f
0x140aafe0f: lea    r8,[rbx+0x68]
0x140aafe13: mov    r9d,0x5
0x140aafe19: lea    rdx,[rbx+0x58]
0x140aafe1d: jmp    0x140aafe9b
0x140aafe1f: cmp    edi,0x2
0x140aafe22: jne    0x140aafe3c
0x140aafe24: lea    r8,[rbx+0x68]
0x140aafe28: mov    r9d,0x5
0x140aafe2e: lea    rdx,[rbx+0x58]
0x140aafe32: mov    rcx,r15
0x140aafe35: call   0x140d51070
0x140aafe3a: jmp    0x140aafe41
0x140aafe3c: cmp    edi,0x1
0x140aafe3f: jne    0x140aafea3
0x140aafe41: lea    rdx,[rbx+0x48]
0x140aafe45: mov    r9d,0x3
0x140aafe4b: lea    r8,[rbx+0x60]
0x140aafe4f: mov    QWORD PTR [rsp+0x48],rdx
0x140aafe54: mov    rcx,r15
0x140aafe57: call   0x140d51070
0x140aafe5c: call   0x140ed1c30
0x140aafe61: mov    r8d,eax
0x140aafe64: mov    eax,0x3
0x140aafe69: mul    r8d
0x140aafe6c: mov    ecx,r8d
0x140aafe6f: sub    ecx,edx
0x140aafe71: shr    ecx,1
0x140aafe73: add    ecx,edx
0x140aafe75: shr    ecx,0x1e
0x140aafe78: imul   ecx,ecx,0x7fffffff
0x140aafe7e: sub    r8d,ecx
0x140aafe81: cmp    r8d,0x147ae15
0x140aafe88: jae    0x140aafea3
0x140aafe8a: lea    rsi,[rbx+0x4c]
0x140aafe8e: mov    r9d,0x3
0x140aafe94: mov    rdx,rsi
0x140aafe97: lea    r8,[rbx+0x62]
0x140aafe9b: mov    rcx,r15
0x140aafe9e: call   0x140d51070
0x140aafea3: call   0x140ed1c30
0x140aafea8: mov    r8d,eax
0x140aafeab: mov    eax,0x3
0x140aafeb0: mul    r8d
0x140aafeb3: mov    ecx,r8d
0x140aafeb6: sub    ecx,edx
0x140aafeb8: shr    ecx,1
0x140aafeba: add    ecx,edx
0x140aafebc: shr    ecx,0x1e
0x140aafebf: imul   ecx,ecx,0x7fffffff
0x140aafec5: sub    r8d,ecx
0x140aafec8: cmp    r8d,0x147ae15
0x140aafecf: jae    0x140aafeea
0x140aafed1: lea    r13,[rbx+0x50]
0x140aafed5: mov    r9d,0x4
0x140aafedb: mov    rdx,r13
0x140aafede: lea    r8,[rbx+0x64]
0x140aafee2: mov    rcx,r15
0x140aafee5: call   0x140d51070
0x140aafeea: cmp    WORD PTR [rbx+0x66],0x1
0x140aafeef: lea    rbp,[rbx+0x66]
0x140aafef3: mov    QWORD PTR [rsp+0x38],rbp
0x140aafef8: jne    0x140aaf704
0x140aafefe: movsxd rax,DWORD PTR [rbx+0x54]
0x140aaff02: lea    r14,[rbx+0x54]
0x140aaff06: test   eax,eax
0x140aaff08: js     0x140aaf704
0x140aaff0e: mov    rcx,QWORD PTR [rip+0x1a666bb]        # 0x1425165d0
0x140aaff15: mov    rdx,rax
0x140aaff18: mov    rax,QWORD PTR [rip+0x1a666b9]        # 0x1425165d8
0x140aaff1f: sub    rax,rcx
0x140aaff22: sar    rax,0x3
0x140aaff26: cmp    rdx,rax
0x140aaff29: jae    0x140aaf704
0x140aaff2f: mov    rax,QWORD PTR [rcx+rdx*8]
0x140aaff33: mov    rdi,QWORD PTR [rsp+0x28]
0x140aaff38: cmp    QWORD PTR [rax+0x30],0x0
0x140aaff3d: je     0x140aaf709
0x140aaff43: lea    rbp,[rbx+0x66]
0x140aaff47: xor    eax,eax
0x140aaff49: mov    QWORD PTR [rsp+0x38],rbp
0x140aaff4e: mov    WORD PTR [rbp+0x0],ax
0x140aaff52: jmp    0x140aaf709
0x140aaff57: mov    rcx,QWORD PTR [rsp+0x20]
0x140aaff5c: lea    rbp,[rbx+0x66]
0x140aaff60: lea    r14,[rbx+0x54]
0x140aaff64: mov    QWORD PTR [rsp+0x38],rbp
0x140aaff69: mov    r8,rbp
0x140aaff6c: mov    rdx,r14
0x140aaff6f: mov    r9d,0x2
0x140aaff75: call   0x140d51070
0x140aaff7a: call   0x140ed1c30
0x140aaff7f: mov    r8d,eax
0x140aaff82: mov    eax,0x3
0x140aaff87: mul    r8d
0x140aaff8a: mov    ecx,r8d
0x140aaff8d: mov    eax,0xbfffffff
0x140aaff92: sub    ecx,edx
0x140aaff94: shr    ecx,1
0x140aaff96: add    ecx,edx
0x140aaff98: shr    ecx,0x1e
0x140aaff9b: imul   ecx,ecx,0x7fffffff
0x140aaffa1: sub    r8d,ecx
0x140aaffa4: mul    r8d
0x140aaffa7: mov    edi,edx
0x140aaffa9: shr    edi,0x1d
0x140aaffac: call   0x140ed1c30
0x140aaffb1: mov    r8d,eax
0x140aaffb4: mov    eax,0x3
0x140aaffb9: mul    r8d
0x140aaffbc: mov    ecx,r8d
0x140aaffbf: sub    ecx,edx
0x140aaffc1: shr    ecx,1
0x140aaffc3: add    ecx,edx
0x140aaffc5: shr    ecx,0x1e
0x140aaffc8: imul   ecx,ecx,0x7fffffff
0x140aaffce: sub    r8d,ecx
0x140aaffd1: cmp    r8d,0x28f5c29
0x140aaffd8: jb     0x140aafffe
0x140aaffda: call   0x140ed1c30
0x140aaffdf: mov    edi,eax
0x140aaffe1: mov    eax,0x3
0x140aaffe6: mul    edi
0x140aaffe8: mov    eax,edi
0x140aaffea: sub    eax,edx
0x140aaffec: shr    eax,1
0x140aaffee: add    eax,edx
0x140aafff0: shr    eax,0x1e
0x140aafff3: imul   eax,eax,0x7fffffff
0x140aafff9: sub    edi,eax
0x140aafffb: shr    edi,0x1e
0x140aafffe: test   edi,edi
0x140ab0000: jne    0x140ab0012
0x140ab0002: lea    r8,[rbx+0x68]
0x140ab0006: mov    r9d,0x5
0x140ab000c: lea    rdx,[rbx+0x58]
0x140ab0010: jmp    0x140ab008e
0x140ab0012: cmp    edi,0x2
0x140ab0015: jne    0x140ab002f
0x140ab0017: lea    r8,[rbx+0x68]
0x140ab001b: mov    r9d,0x5
0x140ab0021: lea    rdx,[rbx+0x58]
0x140ab0025: mov    rcx,r15
0x140ab0028: call   0x140d51070
0x140ab002d: jmp    0x140ab0034
0x140ab002f: cmp    edi,0x1
0x140ab0032: jne    0x140ab0096
0x140ab0034: lea    rdx,[rbx+0x48]
0x140ab0038: mov    r9d,0x3
0x140ab003e: lea    r8,[rbx+0x60]
0x140ab0042: mov    QWORD PTR [rsp+0x48],rdx
0x140ab0047: mov    rcx,r15
0x140ab004a: call   0x140d51070
0x140ab004f: call   0x140ed1c30
0x140ab0054: mov    r8d,eax
0x140ab0057: mov    eax,0x3
0x140ab005c: mul    r8d
0x140ab005f: mov    ecx,r8d
0x140ab0062: sub    ecx,edx
0x140ab0064: shr    ecx,1
0x140ab0066: add    ecx,edx
0x140ab0068: shr    ecx,0x1e
0x140ab006b: imul   ecx,ecx,0x7fffffff
0x140ab0071: sub    r8d,ecx
0x140ab0074: cmp    r8d,0x147ae15
0x140ab007b: jae    0x140ab0096
0x140ab007d: lea    rsi,[rbx+0x4c]
0x140ab0081: mov    r9d,0x3
0x140ab0087: mov    rdx,rsi
0x140ab008a: lea    r8,[rbx+0x62]
0x140ab008e: mov    rcx,r15
0x140ab0091: call   0x140d51070
0x140ab0096: call   0x140ed1c30
0x140ab009b: mov    r8d,eax
0x140ab009e: mov    eax,0x3
0x140ab00a3: mul    r8d
0x140ab00a6: mov    ecx,r8d
0x140ab00a9: sub    ecx,edx
0x140ab00ab: shr    ecx,1
0x140ab00ad: add    ecx,edx
0x140ab00af: shr    ecx,0x1e
0x140ab00b2: imul   ecx,ecx,0x7fffffff
0x140ab00b8: sub    r8d,ecx
0x140ab00bb: cmp    r8d,0x147ae15
0x140ab00c2: jae    0x140aaf704
0x140ab00c8: lea    r13,[rbx+0x50]
0x140ab00cc: mov    r9d,0x4
0x140ab00d2: mov    rdx,r13
0x140ab00d5: lea    r8,[rbx+0x64]
0x140ab00d9: mov    rcx,r15
0x140ab00dc: call   0x140d51070
0x140ab00e1: jmp    0x140aaf704
0x140ab00e6: call   0x140ed1c30
0x140ab00eb: mov    ebp,eax
0x140ab00ed: lea    r8,[rbx+0x66]
0x140ab00f1: mov    ecx,ebp
0x140ab00f3: mov    eax,0x3
0x140ab00f8: mul    ebp
0x140ab00fa: mov    r9d,0x2
0x140ab0100: sub    ecx,edx
0x140ab0102: shr    ecx,1
0x140ab0104: add    ecx,edx
0x140ab0106: lea    rdx,[rbx+0x54]
0x140ab010a: shr    ecx,0x1e
0x140ab010d: imul   ecx,ecx,0x7fffffff
0x140ab0113: sub    ebp,ecx
0x140ab0115: mov    rcx,QWORD PTR [rsp+0x20]
0x140ab011a: shr    ebp,0x1e
0x140ab011d: test   bpl,bpl
0x140ab0120: cmove  rcx,r15
0x140ab0124: call   0x140d51070
0x140ab0129: call   0x140ed1c30
0x140ab012e: mov    r8d,eax
0x140ab0131: mov    eax,0x3
0x140ab0136: mul    r8d
0x140ab0139: mov    ecx,r8d
0x140ab013c: mov    eax,0xbfffffff
0x140ab0141: sub    ecx,edx
0x140ab0143: shr    ecx,1
0x140ab0145: add    ecx,edx
0x140ab0147: shr    ecx,0x1e
0x140ab014a: imul   ecx,ecx,0x7fffffff
0x140ab0150: sub    r8d,ecx
0x140ab0153: mul    r8d
0x140ab0156: mov    edi,edx
0x140ab0158: shr    edi,0x1d
0x140ab015b: call   0x140ed1c30
0x140ab0160: mov    r8d,eax
0x140ab0163: mov    eax,0x3
0x140ab0168: mul    r8d
0x140ab016b: mov    ecx,r8d
0x140ab016e: sub    ecx,edx
0x140ab0170: shr    ecx,1
0x140ab0172: add    ecx,edx
0x140ab0174: shr    ecx,0x1e
0x140ab0177: imul   ecx,ecx,0x7fffffff
0x140ab017d: sub    r8d,ecx
0x140ab0180: cmp    r8d,0x28f5c29
0x140ab0187: jb     0x140ab01ad
0x140ab0189: call   0x140ed1c30
0x140ab018e: mov    edi,eax
0x140ab0190: mov    eax,0x3
0x140ab0195: mul    edi
0x140ab0197: mov    eax,edi
0x140ab0199: sub    eax,edx
0x140ab019b: shr    eax,1
0x140ab019d: add    eax,edx
0x140ab019f: shr    eax,0x1e
0x140ab01a2: imul   eax,eax,0x7fffffff
0x140ab01a8: sub    edi,eax
0x140ab01aa: shr    edi,0x1e
0x140ab01ad: test   edi,edi
0x140ab01af: jne    0x140ab01da
0x140ab01b1: lea    r8,[rbx+0x68]
0x140ab01b5: mov    r9d,0x5
0x140ab01bb: lea    rdx,[rbx+0x58]
0x140ab01bf: test   bpl,bpl
0x140ab01c2: jne    0x140ab0298
0x140ab01c8: mov    rdi,QWORD PTR [rsp+0x20]
0x140ab01cd: mov    rcx,rdi
0x140ab01d0: call   0x140d51070
0x140ab01d5: jmp    0x140ab02a5
0x140ab01da: cmp    edi,0x1
0x140ab01dd: jne    0x140ab01e4
0x140ab01df: sub    dil,bpl
0x140ab01e2: jmp    0x140ab023a
0x140ab01e4: cmp    edi,0x2
0x140ab01e7: jne    0x140ab02a0
0x140ab01ed: call   0x140ed1c30
0x140ab01f2: mov    r8d,eax
0x140ab01f5: mov    r9d,0x5
0x140ab01fb: mov    ecx,r8d
0x140ab01fe: mov    eax,0x3
0x140ab0203: mul    r8d
0x140ab0206: sub    ecx,edx
0x140ab0208: shr    ecx,1
0x140ab020a: add    ecx,edx
0x140ab020c: lea    rdx,[rbx+0x58]
0x140ab0210: shr    ecx,0x1e
0x140ab0213: imul   ecx,ecx,0x7fffffff
0x140ab0219: sub    r8d,ecx
0x140ab021c: mov    rcx,r15
0x140ab021f: shr    r8d,0x1e
0x140ab0223: movzx  edi,r8b
0x140ab0227: lea    r8,[rbx+0x68]
0x140ab022b: test   bpl,bpl
0x140ab022e: jne    0x140ab0235
0x140ab0230: mov    rcx,QWORD PTR [rsp+0x20]
0x140ab0235: call   0x140d51070
0x140ab023a: mov    rcx,QWORD PTR [rsp+0x20]
0x140ab023f: lea    r8,[rbx+0x60]
0x140ab0243: test   dil,dil
0x140ab0246: lea    rdx,[rbx+0x48]
0x140ab024a: mov    r9d,0x3
0x140ab0250: cmove  rcx,r15
0x140ab0254: call   0x140d51070
0x140ab0259: call   0x140ed1c30
0x140ab025e: mov    r8d,eax
0x140ab0261: mov    eax,0x3
0x140ab0266: mul    r8d
0x140ab0269: mov    ecx,r8d
0x140ab026c: sub    ecx,edx
0x140ab026e: shr    ecx,1
0x140ab0270: add    ecx,edx
0x140ab0272: shr    ecx,0x1e
0x140ab0275: imul   ecx,ecx,0x7fffffff
0x140ab027b: sub    r8d,ecx
0x140ab027e: cmp    r8d,0x147ae15
0x140ab0285: jae    0x140ab02a0
0x140ab0287: lea    rsi,[rbx+0x4c]
0x140ab028b: mov    r9d,0x3
0x140ab0291: mov    rdx,rsi
0x140ab0294: lea    r8,[rbx+0x62]
0x140ab0298: mov    rcx,r15
0x140ab029b: call   0x140d51070
0x140ab02a0: mov    rdi,QWORD PTR [rsp+0x20]
0x140ab02a5: call   0x140ed1c30
0x140ab02aa: mov    r8d,eax
0x140ab02ad: mov    eax,0x3
0x140ab02b2: mul    r8d
0x140ab02b5: mov    ecx,r8d
0x140ab02b8: sub    ecx,edx
0x140ab02ba: shr    ecx,1
0x140ab02bc: add    ecx,edx
0x140ab02be: shr    ecx,0x1e
0x140ab02c1: imul   ecx,ecx,0x7fffffff
0x140ab02c7: sub    r8d,ecx
0x140ab02ca: cmp    r8d,0x147ae15
0x140ab02d1: jae    0x140ab031a
0x140ab02d3: call   0x140ed1c30
0x140ab02d8: mov    r9d,eax
0x140ab02db: lea    r8,[rbx+0x64]
0x140ab02df: mov    ecx,r9d
0x140ab02e2: mov    eax,0x3
0x140ab02e7: mul    r9d
0x140ab02ea: sub    ecx,edx
0x140ab02ec: shr    ecx,1
0x140ab02ee: add    ecx,edx
0x140ab02f0: lea    rdx,[rbx+0x50]
0x140ab02f4: shr    ecx,0x1e
0x140ab02f7: imul   eax,ecx,0x7fffffff
0x140ab02fd: mov    rcx,rdi
0x140ab0300: sub    r9d,eax
0x140ab0303: cmp    r9d,0x40000000
0x140ab030a: mov    r9d,0x4
0x140ab0310: jae    0x140ab0315
0x140ab0312: mov    rcx,r15
0x140ab0315: call   0x140d51070
0x140ab031a: cmp    WORD PTR [rbx+0x66],0x0
0x140ab031f: lea    rbp,[rbx+0x66]
0x140ab0323: mov    QWORD PTR [rsp+0x38],rbp
0x140ab0328: jne    0x140aaf704
0x140ab032e: movsxd rax,DWORD PTR [rbx+0x54]
0x140ab0332: lea    r14,[rbx+0x54]
0x140ab0336: test   eax,eax
0x140ab0338: js     0x140aaf704
0x140ab033e: mov    rcx,QWORD PTR [rip+0x1a6628b]        # 0x1425165d0
0x140ab0345: mov    rdx,rax
0x140ab0348: mov    rax,QWORD PTR [rip+0x1a66289]        # 0x1425165d8
0x140ab034f: sub    rax,rcx
0x140ab0352: sar    rax,0x3
0x140ab0356: cmp    rdx,rax
0x140ab0359: jae    0x140aaf704
0x140ab035f: mov    rax,QWORD PTR [rcx+rdx*8]
0x140ab0363: mov    rdi,QWORD PTR [rsp+0x28]
0x140ab0368: cmp    QWORD PTR [rax+0x50],0x0
0x140ab036d: je     0x140aaf709
0x140ab0373: lea    rbp,[rbx+0x66]
0x140ab0377: mov    WORD PTR [rbp+0x0],0x1
0x140ab037d: mov    QWORD PTR [rsp+0x38],rbp
0x140ab0382: jmp    0x140aaf709
0x140ab0387: call   0x140ed1c30
0x140ab038c: mov    r8d,eax
0x140ab038f: mov    eax,0x3
0x140ab0394: mul    r8d
0x140ab0397: mov    ecx,r8d
0x140ab039a: sub    ecx,edx
0x140ab039c: shr    ecx,1
0x140ab039e: add    ecx,edx
0x140ab03a0: shr    ecx,0x1e
0x140ab03a3: imul   ecx,ecx,0x7fffffff
0x140ab03a9: sub    r8d,ecx
0x140ab03ac: cmp    r8d,0x2aaaaaab
0x140ab03b3: jae    0x140ab0563
0x140ab03b9: call   0x140ed1c30
0x140ab03be: mov    r8d,eax
0x140ab03c1: mov    eax,0x3
0x140ab03c6: mul    r8d
0x140ab03c9: mov    ecx,r8d
0x140ab03cc: sub    ecx,edx
0x140ab03ce: shr    ecx,1
0x140ab03d0: add    ecx,edx
0x140ab03d2: shr    ecx,0x1e
0x140ab03d5: imul   ecx,ecx,0x7fffffff
0x140ab03db: sub    r8d,ecx
0x140ab03de: cmp    r8d,0x40000000
0x140ab03e5: jb     0x140ab04b9
0x140ab03eb: xor    eax,eax
0x140ab03ed: mov    QWORD PTR [rbx+0x10],rax
0x140ab03f1: mov    rax,rbx
0x140ab03f4: cmp    QWORD PTR [rbx+0x18],0xf
0x140ab03f9: jbe    0x140ab03fe
0x140ab03fb: mov    rax,QWORD PTR [rbx]
0x140ab03fe: mov    rcx,QWORD PTR [rsp+0x20]
0x140ab0403: lea    r8,[rsp+0x40]
0x140ab0408: mov    r9d,0x2
0x140ab040e: mov    BYTE PTR [rax],0x0
0x140ab0411: lea    rdx,[rsp+0x64]
0x140ab0416: call   0x140d51070
0x140ab041b: movsxd rax,DWORD PTR [rsp+0x64]
0x140ab0420: movsxd rcx,DWORD PTR [rbx+0x6c]
0x140ab0424: test   eax,eax
0x140ab0426: js     0x140ab0492
0x140ab0428: mov    rdx,rax
0x140ab042b: mov    rax,QWORD PTR [rip+0x1a661a6]        # 0x1425165d8
0x140ab0432: sub    rax,QWORD PTR [rip+0x1a66197]        # 0x1425165d0
0x140ab0439: sar    rax,0x3
0x140ab043d: cmp    rdx,rax
0x140ab0440: jae    0x140ab0492
0x140ab0442: test   ecx,ecx
0x140ab0444: js     0x140ab0492
0x140ab0446: mov    rax,QWORD PTR [rip+0x1a661bb]        # 0x142516608
0x140ab044d: mov    r8,QWORD PTR [rip+0x1a661ac]        # 0x142516600
0x140ab0454: sub    rax,r8
0x140ab0457: sar    rax,0x3
0x140ab045b: cmp    rcx,rax
0x140ab045e: jae    0x140ab0492
0x140ab0460: mov    rax,QWORD PTR [r8+rcx*8]
0x140ab0464: mov    r8,QWORD PTR [rax+0x50]
0x140ab0468: mov    rcx,QWORD PTR [rax+0x58]
0x140ab046c: sub    rcx,r8
0x140ab046f: sar    rcx,0x3
0x140ab0473: cmp    rcx,rdx
0x140ab0476: jb     0x140ab0492
0x140ab0478: mov    rdx,QWORD PTR [r8+rdx*8]
0x140ab047c: cmp    QWORD PTR [rdx+0x18],0xf
0x140ab0481: mov    r8,QWORD PTR [rdx+0x10]
0x140ab0485: jbe    0x140ab048a
0x140ab0487: mov    rdx,QWORD PTR [rdx]
0x140ab048a: mov    rcx,rbx
0x140ab048d: call   0x140070fd0
0x140ab0492: mov    rdi,QWORD PTR [rsp+0x28]
0x140ab0497: mov    rcx,QWORD PTR [rsp+0x20]
0x140ab049c: lea    rdx,[rbx+0x48]
0x140ab04a0: lea    r8,[rbx+0x60]
0x140ab04a4: mov    QWORD PTR [rsp+0x48],rdx
0x140ab04a9: mov    r9d,0x3
0x140ab04af: call   0x140d51070
0x140ab04b4: jmp    0x140aaf709
0x140ab04b9: call   0x140ed1c30
0x140ab04be: mov    r8d,eax
0x140ab04c1: mov    eax,0x3
0x140ab04c6: mul    r8d
0x140ab04c9: mov    ecx,r8d
0x140ab04cc: sub    ecx,edx
0x140ab04ce: shr    ecx,1
0x140ab04d0: add    ecx,edx
0x140ab04d2: shr    ecx,0x1e
0x140ab04d5: imul   ecx,ecx,0x7fffffff
0x140ab04db: sub    r8d,ecx
0x140ab04de: shr    r8d,0x1e
0x140ab04e2: test   r8d,r8d
0x140ab04e5: je     0x140ab0528
0x140ab04e7: cmp    r8d,0x1
0x140ab04eb: jne    0x140ab0492
0x140ab04ed: lea    rdi,[rbx+0x40]
0x140ab04f1: xor    r9d,r9d
0x140ab04f4: mov    rdx,rdi
0x140ab04f7: mov    QWORD PTR [rsp+0x28],rdi
0x140ab04fc: lea    r8,[rbx+0x5c]
0x140ab0500: mov    rcx,r15
0x140ab0503: call   0x140d51070
0x140ab0508: mov    rcx,QWORD PTR [rsp+0x20]
0x140ab050d: lea    r12,[rbx+0x44]
0x140ab0511: mov    rdx,r12
0x140ab0514: lea    r8,[rbx+0x5e]
0x140ab0518: mov    r9d,0x1
0x140ab051e: call   0x140d51070
0x140ab0523: jmp    0x140ab0497
0x140ab0528: mov    rcx,QWORD PTR [rsp+0x20]
0x140ab052d: lea    rdi,[rbx+0x40]
0x140ab0531: mov    rdx,rdi
0x140ab0534: mov    QWORD PTR [rsp+0x28],rdi
0x140ab0539: lea    r8,[rbx+0x5c]
0x140ab053d: xor    r9d,r9d
0x140ab0540: call   0x140d51070
0x140ab0545: lea    r12,[rbx+0x44]
0x140ab0549: mov    r9d,0x1
0x140ab054f: mov    rdx,r12
0x140ab0552: lea    r8,[rbx+0x5e]
0x140ab0556: mov    rcx,r15
0x140ab0559: call   0x140d51070
0x140ab055e: jmp    0x140ab0497
0x140ab0563: call   0x140ed1c30
0x140ab0568: mov    ebp,eax
0x140ab056a: lea    r8,[rbx+0x66]
0x140ab056e: mov    ecx,ebp
0x140ab0570: mov    eax,0x3
0x140ab0575: mul    ebp
0x140ab0577: mov    r9d,0x2
0x140ab057d: sub    ecx,edx
0x140ab057f: shr    ecx,1
0x140ab0581: add    ecx,edx
0x140ab0583: lea    rdx,[rbx+0x54]
0x140ab0587: shr    ecx,0x1e
0x140ab058a: imul   ecx,ecx,0x7fffffff
0x140ab0590: sub    ebp,ecx
0x140ab0592: mov    rcx,QWORD PTR [rsp+0x20]
0x140ab0597: shr    ebp,0x1e
0x140ab059a: test   bpl,bpl
0x140ab059d: cmove  rcx,r15
0x140ab05a1: call   0x140d51070
0x140ab05a6: call   0x140ed1c30
0x140ab05ab: mov    r8d,eax
0x140ab05ae: mov    eax,0x3
0x140ab05b3: mul    r8d
0x140ab05b6: mov    ecx,r8d
0x140ab05b9: mov    eax,0xbfffffff
0x140ab05be: sub    ecx,edx
0x140ab05c0: shr    ecx,1
0x140ab05c2: add    ecx,edx
0x140ab05c4: shr    ecx,0x1e
0x140ab05c7: imul   ecx,ecx,0x7fffffff
0x140ab05cd: sub    r8d,ecx
0x140ab05d0: mul    r8d
0x140ab05d3: mov    edi,edx
0x140ab05d5: shr    edi,0x1d
0x140ab05d8: call   0x140ed1c30
0x140ab05dd: mov    r8d,eax
0x140ab05e0: mov    eax,0x3
0x140ab05e5: mul    r8d
0x140ab05e8: mov    ecx,r8d
0x140ab05eb: sub    ecx,edx
0x140ab05ed: shr    ecx,1
0x140ab05ef: add    ecx,edx
0x140ab05f1: shr    ecx,0x1e
0x140ab05f4: imul   ecx,ecx,0x7fffffff
0x140ab05fa: sub    r8d,ecx
0x140ab05fd: cmp    r8d,0x28f5c29
0x140ab0604: jb     0x140ab062a
0x140ab0606: call   0x140ed1c30
0x140ab060b: mov    edi,eax
0x140ab060d: mov    eax,0x3
0x140ab0612: mul    edi
0x140ab0614: mov    eax,edi
0x140ab0616: sub    eax,edx
0x140ab0618: shr    eax,1
0x140ab061a: add    eax,edx
0x140ab061c: shr    eax,0x1e
0x140ab061f: imul   eax,eax,0x7fffffff
0x140ab0625: sub    edi,eax
0x140ab0627: shr    edi,0x1e
0x140ab062a: test   edi,edi
0x140ab062c: jne    0x140ab0657
0x140ab062e: lea    r8,[rbx+0x68]
0x140ab0632: mov    r9d,0x5
0x140ab0638: lea    rdx,[rbx+0x58]
0x140ab063c: test   bpl,bpl
0x140ab063f: jne    0x140ab0715
0x140ab0645: mov    rdi,QWORD PTR [rsp+0x20]
0x140ab064a: mov    rcx,rdi
0x140ab064d: call   0x140d51070
0x140ab0652: jmp    0x140ab0722
0x140ab0657: cmp    edi,0x1
0x140ab065a: jne    0x140ab0661
0x140ab065c: sub    dil,bpl
0x140ab065f: jmp    0x140ab06b7
0x140ab0661: cmp    edi,0x2
0x140ab0664: jne    0x140ab071d
0x140ab066a: call   0x140ed1c30
0x140ab066f: mov    r8d,eax
0x140ab0672: mov    r9d,0x5
0x140ab0678: mov    ecx,r8d
0x140ab067b: mov    eax,0x3
0x140ab0680: mul    r8d
0x140ab0683: sub    ecx,edx
0x140ab0685: shr    ecx,1
0x140ab0687: add    ecx,edx
0x140ab0689: lea    rdx,[rbx+0x58]
0x140ab068d: shr    ecx,0x1e
0x140ab0690: imul   ecx,ecx,0x7fffffff
0x140ab0696: sub    r8d,ecx
0x140ab0699: mov    rcx,r15
0x140ab069c: shr    r8d,0x1e
0x140ab06a0: movzx  edi,r8b
0x140ab06a4: lea    r8,[rbx+0x68]
0x140ab06a8: test   bpl,bpl
0x140ab06ab: jne    0x140ab06b2
0x140ab06ad: mov    rcx,QWORD PTR [rsp+0x20]
0x140ab06b2: call   0x140d51070
0x140ab06b7: mov    rcx,QWORD PTR [rsp+0x20]
0x140ab06bc: lea    r8,[rbx+0x60]
0x140ab06c0: test   dil,dil
0x140ab06c3: lea    rdx,[rbx+0x48]
0x140ab06c7: mov    r9d,0x3
0x140ab06cd: cmove  rcx,r15
0x140ab06d1: call   0x140d51070
0x140ab06d6: call   0x140ed1c30
0x140ab06db: mov    r8d,eax
0x140ab06de: mov    eax,0x3
0x140ab06e3: mul    r8d
0x140ab06e6: mov    ecx,r8d
0x140ab06e9: sub    ecx,edx
0x140ab06eb: shr    ecx,1
0x140ab06ed: add    ecx,edx
0x140ab06ef: shr    ecx,0x1e
0x140ab06f2: imul   ecx,ecx,0x7fffffff
0x140ab06f8: sub    r8d,ecx
0x140ab06fb: cmp    r8d,0x147ae15
0x140ab0702: jae    0x140ab071d
0x140ab0704: lea    rsi,[rbx+0x4c]
0x140ab0708: mov    r9d,0x3
0x140ab070e: mov    rdx,rsi
0x140ab0711: lea    r8,[rbx+0x62]
0x140ab0715: mov    rcx,r15
0x140ab0718: call   0x140d51070
0x140ab071d: mov    rdi,QWORD PTR [rsp+0x20]
0x140ab0722: call   0x140ed1c30
0x140ab0727: mov    r8d,eax
0x140ab072a: mov    eax,0x3
0x140ab072f: mul    r8d
0x140ab0732: mov    ecx,r8d
0x140ab0735: sub    ecx,edx
0x140ab0737: shr    ecx,1
0x140ab0739: add    ecx,edx
0x140ab073b: shr    ecx,0x1e
0x140ab073e: imul   ecx,ecx,0x7fffffff
0x140ab0744: sub    r8d,ecx
0x140ab0747: cmp    r8d,0x147ae15
0x140ab074e: jae    0x140aafeea
0x140ab0754: call   0x140ed1c30
0x140ab0759: mov    r9d,eax
0x140ab075c: lea    r8,[rbx+0x64]
0x140ab0760: mov    ecx,r9d
0x140ab0763: mov    eax,0x3
0x140ab0768: mul    r9d
0x140ab076b: sub    ecx,edx
0x140ab076d: shr    ecx,1
0x140ab076f: add    ecx,edx
0x140ab0771: lea    rdx,[rbx+0x50]
0x140ab0775: shr    ecx,0x1e
0x140ab0778: imul   eax,ecx,0x7fffffff
0x140ab077e: mov    rcx,rdi
0x140ab0781: sub    r9d,eax
0x140ab0784: cmp    r9d,0x40000000
0x140ab078b: mov    r9d,0x4
0x140ab0791: jae    0x140aafee5
0x140ab0797: jmp    0x140aafee2
