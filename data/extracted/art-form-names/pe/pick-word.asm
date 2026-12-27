0x140d51070: mov    QWORD PTR [rsp+0x8],rbx
0x140d51075: mov    QWORD PTR [rsp+0x10],rbp
0x140d5107a: mov    QWORD PTR [rsp+0x18],rsi
0x140d5107f: push   rdi
0x140d51080: push   r14
0x140d51082: push   r15
0x140d51084: sub    rsp,0x20
0x140d51088: movsxd rdi,r9d
0x140d5108b: mov    r15,r8
0x140d5108e: mov    rbp,rdx
0x140d51091: mov    r14,rcx
0x140d51094: lea    rax,[rdi+rdi*2]
0x140d51098: mov    rbx,QWORD PTR [rcx+rax*8+0x8]
0x140d5109d: lea    rsi,[rcx+rax*8]
0x140d510a1: sub    rbx,QWORD PTR [rsi]
0x140d510a4: sar    rbx,0x2
0x140d510a8: test   rbx,rbx
0x140d510ab: je     0x140d5111a
0x140d510ad: cmp    ebx,0x1
0x140d510b0: ja     0x140d510b6
0x140d510b2: xor    eax,eax
0x140d510b4: jmp    0x140d510ee
0x140d510b6: call   0x140ed1c30
0x140d510bb: mov    r8d,eax
0x140d510be: mov    eax,0x3
0x140d510c3: mul    r8d
0x140d510c6: mov    ecx,r8d
0x140d510c9: mov    eax,0x7fffffff
0x140d510ce: sub    ecx,edx
0x140d510d0: shr    ecx,1
0x140d510d2: add    ecx,edx
0x140d510d4: xor    edx,edx
0x140d510d6: div    ebx
0x140d510d8: shr    ecx,0x1e
0x140d510db: xor    edx,edx
0x140d510dd: imul   ecx,ecx,0x7fffffff
0x140d510e3: sub    r8d,ecx
0x140d510e6: lea    ecx,[rax+0x1]
0x140d510e9: mov    eax,r8d
0x140d510ec: div    ecx
0x140d510ee: cdqe
0x140d510f0: lea    rdx,[rax*4+0x0]
0x140d510f8: mov    rax,QWORD PTR [rsi]
0x140d510fb: mov    ecx,DWORD PTR [rdx+rax*1]
0x140d510fe: lea    rax,[rdi+rdi*2]
0x140d51102: mov    DWORD PTR [rbp+0x0],ecx
0x140d51105: mov    rcx,QWORD PTR [r14+rax*8+0x90]
0x140d5110d: movzx  eax,WORD PTR [rdx+rcx*1]
0x140d51111: mov    WORD PTR [r15],ax
0x140d51115: jmp    0x140d511ba
0x140d5111a: mov    rbx,QWORD PTR [rip+0x17c54b7]        # 0x1425165d8
0x140d51121: sub    rbx,QWORD PTR [rip+0x17c54a8]        # 0x1425165d0
0x140d51128: sar    rbx,0x3
0x140d5112c: cmp    ebx,0x1
0x140d5112f: ja     0x140d51135
0x140d51131: xor    eax,eax
0x140d51133: jmp    0x140d5116d
0x140d51135: call   0x140ed1c30
0x140d5113a: mov    r8d,eax
0x140d5113d: mov    eax,0x3
0x140d51142: mul    r8d
0x140d51145: mov    ecx,r8d
0x140d51148: mov    eax,0x7fffffff
0x140d5114d: sub    ecx,edx
0x140d5114f: shr    ecx,1
0x140d51151: add    ecx,edx
0x140d51153: xor    edx,edx
0x140d51155: div    ebx
0x140d51157: shr    ecx,0x1e
0x140d5115a: xor    edx,edx
0x140d5115c: imul   ecx,ecx,0x7fffffff
0x140d51162: sub    r8d,ecx
0x140d51165: lea    ecx,[rax+0x1]
0x140d51168: mov    eax,r8d
0x140d5116b: div    ecx
0x140d5116d: mov    DWORD PTR [rbp+0x0],eax
0x140d51170: call   0x140ed1c30
0x140d51175: mov    r8d,eax
0x140d51178: mov    eax,0x3
0x140d5117d: mul    r8d
0x140d51180: mov    ecx,r8d
0x140d51183: mov    eax,0x1ffffff1
0x140d51188: sub    ecx,edx
0x140d5118a: shr    ecx,1
0x140d5118c: add    ecx,edx
0x140d5118e: shr    ecx,0x1e
0x140d51191: imul   ecx,ecx,0x7fffffff
0x140d51197: sub    r8d,ecx
0x140d5119a: lea    rcx,[rip+0x9e6007]        # 0x1417371a8
0x140d511a1: mul    r8d
0x140d511a4: sub    r8d,edx
0x140d511a7: shr    r8d,1
0x140d511aa: add    r8d,edx
0x140d511ad: shr    r8d,0x1b
0x140d511b1: mov    WORD PTR [r15],r8w
0x140d511b5: call   0x140547e30
0x140d511ba: mov    rbx,QWORD PTR [rsp+0x40]
0x140d511bf: mov    rbp,QWORD PTR [rsp+0x48]
0x140d511c4: mov    rsi,QWORD PTR [rsp+0x50]
0x140d511c9: add    rsp,0x20
0x140d511cd: pop    r15
0x140d511cf: pop    r14
0x140d511d1: pop    rdi
0x140d511d2: ret
