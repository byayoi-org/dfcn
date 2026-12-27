0x1403d1360: mov    QWORD PTR [rsp+0x8],rbx
0x1403d1365: mov    QWORD PTR [rsp+0x10],rbp
0x1403d136a: mov    QWORD PTR [rsp+0x18],rsi
0x1403d136f: mov    QWORD PTR [rsp+0x20],rdi
0x1403d1374: push   r14
0x1403d1376: sub    rsp,0x70
0x1403d137a: mov    r14,rdx
0x1403d137d: mov    rdi,rcx
0x1403d1380: lea    rcx,[rsp+0x30]
0x1403d1385: call   0x1400ed970
0x1403d138a: nop
0x1403d138b: mov    rsi,QWORD PTR [rdi+0x8]
0x1403d138f: mov    rbx,QWORD PTR [rdi]
0x1403d1392: cmp    rbx,rsi
0x1403d1395: je     0x1403d13bb
0x1403d1397: nop    WORD PTR [rax+rax*1+0x0]
0x1403d13a0: mov    r8,rbx
0x1403d13a3: lea    rdx,[rsp+0x20]
0x1403d13a8: lea    rcx,[rsp+0x30]
0x1403d13ad: call   0x1403da420
0x1403d13b2: add    rbx,0x4
0x1403d13b6: cmp    rbx,rsi
0x1403d13b9: jne    0x1403d13a0
0x1403d13bb: mov    rsi,QWORD PTR [r14+0x8]
0x1403d13bf: mov    rbx,QWORD PTR [r14]
0x1403d13c2: cmp    rbx,rsi
0x1403d13c5: je     0x1403d1486
0x1403d13cb: movabs rbp,0x100000001b3
0x1403d13d5: movabs r14,0xcbf29ce484222325
0x1403d13df: nop
0x1403d13e0: movzx  edx,BYTE PTR [rbx]
0x1403d13e3: xor    rdx,r14
0x1403d13e6: imul   rdx,rbp
0x1403d13ea: movzx  eax,BYTE PTR [rbx+0x1]
0x1403d13ee: xor    rdx,rax
0x1403d13f1: imul   rdx,rbp
0x1403d13f5: movzx  eax,BYTE PTR [rbx+0x2]
0x1403d13f9: xor    rdx,rax
0x1403d13fc: imul   rdx,rbp
0x1403d1400: movzx  eax,BYTE PTR [rbx+0x3]
0x1403d1404: xor    rdx,rax
0x1403d1407: imul   rdx,rbp
0x1403d140b: and    rdx,QWORD PTR [rsp+0x60]
0x1403d1410: shl    rdx,0x4
0x1403d1414: add    rdx,QWORD PTR [rsp+0x48]
0x1403d1419: mov    rax,QWORD PTR [rdx+0x8]
0x1403d141d: cmp    rax,QWORD PTR [rsp+0x38]
0x1403d1422: je     0x1403d1440
0x1403d1424: mov    rdx,QWORD PTR [rdx]
0x1403d1427: mov    ecx,DWORD PTR [rbx]
0x1403d1429: cmp    ecx,DWORD PTR [rax+0x10]
0x1403d142c: je     0x1403d1442
0x1403d142e: xchg   ax,ax
0x1403d1430: cmp    rax,rdx
0x1403d1433: je     0x1403d1440
0x1403d1435: mov    rax,QWORD PTR [rax+0x8]
0x1403d1439: cmp    ecx,DWORD PTR [rax+0x10]
0x1403d143c: jne    0x1403d1430
0x1403d143e: jmp    0x1403d1442
0x1403d1440: xor    eax,eax
0x1403d1442: test   rax,rax
0x1403d1445: jne    0x1403d1479
0x1403d1447: mov    rdx,QWORD PTR [rdi+0x8]
0x1403d144b: cmp    rdx,QWORD PTR [rdi+0x10]
0x1403d144f: je     0x1403d145c
0x1403d1451: mov    eax,DWORD PTR [rbx]
0x1403d1453: mov    DWORD PTR [rdx],eax
0x1403d1455: add    QWORD PTR [rdi+0x8],0x4
0x1403d145a: jmp    0x1403d1467
0x1403d145c: mov    r8,rbx
0x1403d145f: mov    rcx,rdi
0x1403d1462: call   0x1400723e0
0x1403d1467: mov    r8,rbx
0x1403d146a: lea    rdx,[rsp+0x20]
0x1403d146f: lea    rcx,[rsp+0x30]
0x1403d1474: call   0x1403da420
0x1403d1479: add    rbx,0x4
0x1403d147d: cmp    rbx,rsi
0x1403d1480: jne    0x1403d13e0
0x1403d1486: lea    rcx,[rsp+0x48]
0x1403d148b: call   0x140068130
0x1403d1490: lea    rcx,[rsp+0x38]
0x1403d1495: call   0x1400eda90
0x1403d149a: lea    r11,[rsp+0x70]
0x1403d149f: mov    rbx,QWORD PTR [r11+0x10]
0x1403d14a3: mov    rbp,QWORD PTR [r11+0x18]
0x1403d14a7: mov    rsi,QWORD PTR [r11+0x20]
0x1403d14ab: mov    rdi,QWORD PTR [r11+0x28]
0x1403d14af: mov    rsp,r11
0x1403d14b2: pop    r14
0x1403d14b4: ret
