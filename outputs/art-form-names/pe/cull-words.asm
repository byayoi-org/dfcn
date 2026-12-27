0x140d56e60: mov    QWORD PTR [rsp+0x8],rbx
0x140d56e65: mov    QWORD PTR [rsp+0x10],rsi
0x140d56e6a: push   rdi
0x140d56e6b: sub    rsp,0x70
0x140d56e6f: mov    rbx,rdx
0x140d56e72: mov    rsi,rcx
0x140d56e75: lea    rcx,[rsp+0x30]
0x140d56e7a: call   0x1400ed970
0x140d56e7f: nop
0x140d56e80: mov    rdi,QWORD PTR [rbx+0x8]
0x140d56e84: mov    rbx,QWORD PTR [rbx]
0x140d56e87: cmp    rbx,rdi
0x140d56e8a: je     0x140d56eab
0x140d56e8c: nop    DWORD PTR [rax+0x0]
0x140d56e90: mov    r8,rbx
0x140d56e93: lea    rdx,[rsp+0x20]
0x140d56e98: lea    rcx,[rsp+0x30]
0x140d56e9d: call   0x1403da420
0x140d56ea2: add    rbx,0x4
0x140d56ea6: cmp    rbx,rdi
0x140d56ea9: jne    0x140d56e90
0x140d56eab: mov    rbx,QWORD PTR [rsi]
0x140d56eae: mov    r11,QWORD PTR [rsi+0x8]
0x140d56eb2: cmp    rbx,r11
0x140d56eb5: je     0x140d56f34
0x140d56eb7: nop    WORD PTR [rax+rax*1+0x0]
0x140d56ec0: mov    rdx,rbx
0x140d56ec3: lea    rcx,[rsp+0x30]
0x140d56ec8: call   0x1403d5990
0x140d56ecd: test   al,al
0x140d56ecf: jne    0x140d56eda
0x140d56ed1: add    rbx,0x4
0x140d56ed5: cmp    rbx,r11
0x140d56ed8: jne    0x140d56ec0
0x140d56eda: cmp    rbx,r11
0x140d56edd: je     0x140d56f34
0x140d56edf: lea    rdi,[rbx+0x4]
0x140d56ee3: cmp    rdi,r11
0x140d56ee6: je     0x140d56f12
0x140d56ee8: nop    DWORD PTR [rax+rax*1+0x0]
0x140d56ef0: mov    rdx,rdi
0x140d56ef3: lea    rcx,[rsp+0x30]
0x140d56ef8: call   0x1403d5990
0x140d56efd: test   al,al
0x140d56eff: jne    0x140d56f09
0x140d56f01: mov    eax,DWORD PTR [rdi]
0x140d56f03: mov    DWORD PTR [rbx],eax
0x140d56f05: add    rbx,0x4
0x140d56f09: add    rdi,0x4
0x140d56f0d: cmp    rdi,r11
0x140d56f10: jne    0x140d56ef0
0x140d56f12: cmp    rbx,r11
0x140d56f15: je     0x140d56f34
0x140d56f17: mov    rdi,QWORD PTR [rsi+0x8]
0x140d56f1b: sub    rdi,r11
0x140d56f1e: mov    r8,rdi
0x140d56f21: mov    rdx,r11
0x140d56f24: mov    rcx,rbx
0x140d56f27: call   0x141558d8a
0x140d56f2c: lea    rax,[rdi+rbx*1]
0x140d56f30: mov    QWORD PTR [rsi+0x8],rax
0x140d56f34: lea    rcx,[rsp+0x48]
0x140d56f39: call   0x140068130
0x140d56f3e: lea    rcx,[rsp+0x38]
0x140d56f43: call   0x1400eda90
0x140d56f48: lea    r11,[rsp+0x70]
0x140d56f4d: mov    rbx,QWORD PTR [r11+0x10]
0x140d56f51: mov    rsi,QWORD PTR [r11+0x18]
0x140d56f55: mov    rsp,r11
0x140d56f58: pop    rdi
0x140d56f59: ret
