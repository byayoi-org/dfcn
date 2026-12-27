0x140d52010: mov    QWORD PTR [rsp+0x8],rbx
0x140d52015: mov    QWORD PTR [rsp+0x10],rsi
0x140d5201a: mov    QWORD PTR [rsp+0x18],rdi
0x140d5201f: mov    QWORD PTR [rsp+0x20],r12
0x140d52024: push   rbp
0x140d52025: push   r14
0x140d52027: push   r15
0x140d52029: mov    rbp,rsp
0x140d5202c: sub    rsp,0x50
0x140d52030: mov    rsi,r9
0x140d52033: mov    r15,r8
0x140d52036: mov    r12,rdx
0x140d52039: xorps  xmm0,xmm0
0x140d5203c: movdqu XMMWORD PTR [rbp-0x18],xmm0
0x140d52041: xor    r14d,r14d
0x140d52044: mov    ecx,r14d
0x140d52047: mov    QWORD PTR [rbp-0x8],rcx
0x140d5204b: mov    edi,r14d
0x140d5204e: mov    rdx,QWORD PTR [r9]
0x140d52051: mov    rax,QWORD PTR [r9+0x8]
0x140d52055: sub    rax,rdx
0x140d52058: sar    rax,0x2
0x140d5205c: test   rax,rax
0x140d5205f: je     0x140d520ba
0x140d52061: mov    ebx,r14d
0x140d52064: movsxd rax,DWORD PTR [rbx+rdx*1]
0x140d52068: test   eax,eax
0x140d5206a: js     0x140d5209a
0x140d5206c: mov    rcx,rax
0x140d5206f: mov    rax,QWORD PTR [rip+0x17c457a]        # 0x1425165f0
0x140d52076: mov    rdx,QWORD PTR [rip+0x17c456b]        # 0x1425165e8
0x140d5207d: sub    rax,rdx
0x140d52080: sar    rax,0x3
0x140d52084: cmp    rcx,rax
0x140d52087: jae    0x140d5209a
0x140d52089: mov    rdx,QWORD PTR [rdx+rcx*8]
0x140d5208d: add    rdx,0x38
0x140d52091: lea    rcx,[rbp-0x18]
0x140d52095: call   0x1403d1360
0x140d5209a: inc    edi
0x140d5209c: add    rbx,0x4
0x140d520a0: mov    rdx,QWORD PTR [rsi]
0x140d520a3: mov    rcx,QWORD PTR [rsi+0x8]
0x140d520a7: sub    rcx,rdx
0x140d520aa: sar    rcx,0x2
0x140d520ae: movsxd rax,edi
0x140d520b1: cmp    rax,rcx
0x140d520b4: jb     0x140d52064
0x140d520b6: mov    rcx,QWORD PTR [rbp-0x8]
0x140d520ba: mov    rsi,QWORD PTR [rbp-0x10]
0x140d520be: mov    rax,rsi
0x140d520c1: mov    rdi,QWORD PTR [rbp-0x18]
0x140d520c5: sub    rax,rdi
0x140d520c8: sar    rax,0x2
0x140d520cc: test   rax,rax
0x140d520cf: jne    0x140d52150
0x140d520d1: mov    rbx,QWORD PTR [rip+0x17c4500]        # 0x1425165d8
0x140d520d8: sub    rbx,QWORD PTR [rip+0x17c44f1]        # 0x1425165d0
0x140d520df: sar    rbx,0x3
0x140d520e3: cmp    rbx,rax
0x140d520e6: jae    0x140d520ee
0x140d520e8: lea    rsi,[rdi+rbx*4]
0x140d520ec: jmp    0x140d5212d
0x140d520ee: jbe    0x140d52131
0x140d520f0: sub    rcx,rdi
0x140d520f3: sar    rcx,0x2
0x140d520f7: cmp    rbx,rcx
0x140d520fa: jbe    0x140d52112
0x140d520fc: mov    rdx,rbx
0x140d520ff: lea    rcx,[rbp-0x18]
0x140d52103: call   0x1400722f0
0x140d52108: mov    rsi,QWORD PTR [rbp-0x10]
0x140d5210c: mov    rdi,QWORD PTR [rbp-0x18]
0x140d52110: jmp    0x140d52131
0x140d52112: sub    rbx,rax
0x140d52115: lea    rbx,[rbx*4+0x0]
0x140d5211d: mov    r8,rbx
0x140d52120: xor    edx,edx
0x140d52122: mov    rcx,rsi
0x140d52125: call   0x141558a86
0x140d5212a: add    rsi,rbx
0x140d5212d: mov    QWORD PTR [rbp-0x10],rsi
0x140d52131: mov    ecx,r14d
0x140d52134: sub    rsi,rdi
0x140d52137: sar    rsi,0x2
0x140d5213b: test   rsi,rsi
0x140d5213e: je     0x140d52150
0x140d52140: mov    DWORD PTR [rdi],ecx
0x140d52142: inc    ecx
0x140d52144: lea    rdi,[rdi+0x4]
0x140d52148: movsxd rax,ecx
0x140d5214b: cmp    rax,rsi
0x140d5214e: jb     0x140d52140
0x140d52150: xorps  xmm0,xmm0
0x140d52153: movdqu XMMWORD PTR [rbp-0x30],xmm0
0x140d52158: mov    rcx,r14
0x140d5215b: mov    QWORD PTR [rbp-0x20],rcx
0x140d5215f: mov    edi,r14d
0x140d52162: mov    rsi,QWORD PTR [rbp+0x40]
0x140d52166: mov    rdx,QWORD PTR [rsi]
0x140d52169: mov    rax,QWORD PTR [rsi+0x8]
0x140d5216d: sub    rax,rdx
0x140d52170: sar    rax,0x2
0x140d52174: test   rax,rax
0x140d52177: je     0x140d521d6
0x140d52179: mov    rbx,r14
0x140d5217c: nop    DWORD PTR [rax+0x0]
0x140d52180: movsxd rax,DWORD PTR [rbx+rdx*1]
0x140d52184: test   eax,eax
0x140d52186: js     0x140d521b6
0x140d52188: mov    rcx,rax
0x140d5218b: mov    rax,QWORD PTR [rip+0x17c445e]        # 0x1425165f0
0x140d52192: mov    rdx,QWORD PTR [rip+0x17c444f]        # 0x1425165e8
0x140d52199: sub    rax,rdx
0x140d5219c: sar    rax,0x3
0x140d521a0: cmp    rcx,rax
0x140d521a3: jae    0x140d521b6
0x140d521a5: mov    rdx,QWORD PTR [rdx+rcx*8]
0x140d521a9: add    rdx,0x38
0x140d521ad: lea    rcx,[rbp-0x30]
0x140d521b1: call   0x1403d1360
0x140d521b6: inc    edi
0x140d521b8: add    rbx,0x4
0x140d521bc: mov    rdx,QWORD PTR [rsi]
0x140d521bf: mov    rcx,QWORD PTR [rsi+0x8]
0x140d521c3: sub    rcx,rdx
0x140d521c6: sar    rcx,0x2
0x140d521ca: movsxd rax,edi
0x140d521cd: cmp    rax,rcx
0x140d521d0: jb     0x140d52180
0x140d521d2: mov    rcx,QWORD PTR [rbp-0x20]
0x140d521d6: mov    rsi,QWORD PTR [rbp-0x28]
0x140d521da: mov    rax,rsi
0x140d521dd: mov    rdi,QWORD PTR [rbp-0x30]
0x140d521e1: sub    rax,rdi
0x140d521e4: sar    rax,0x2
0x140d521e8: test   rax,rax
0x140d521eb: jne    0x140d52270
0x140d521f1: mov    rbx,QWORD PTR [rip+0x17c43e0]        # 0x1425165d8
0x140d521f8: sub    rbx,QWORD PTR [rip+0x17c43d1]        # 0x1425165d0
0x140d521ff: sar    rbx,0x3
0x140d52203: cmp    rbx,rax
0x140d52206: jae    0x140d5220e
0x140d52208: lea    rsi,[rdi+rbx*4]
0x140d5220c: jmp    0x140d5224d
0x140d5220e: jbe    0x140d52251
0x140d52210: sub    rcx,rdi
0x140d52213: sar    rcx,0x2
0x140d52217: cmp    rbx,rcx
0x140d5221a: jbe    0x140d52232
0x140d5221c: mov    rdx,rbx
0x140d5221f: lea    rcx,[rbp-0x30]
0x140d52223: call   0x1400722f0
0x140d52228: mov    rsi,QWORD PTR [rbp-0x28]
0x140d5222c: mov    rdi,QWORD PTR [rbp-0x30]
0x140d52230: jmp    0x140d52251
0x140d52232: sub    rbx,rax
0x140d52235: lea    rbx,[rbx*4+0x0]
0x140d5223d: mov    r8,rbx
0x140d52240: xor    edx,edx
0x140d52242: mov    rcx,rsi
0x140d52245: call   0x141558a86
0x140d5224a: add    rsi,rbx
0x140d5224d: mov    QWORD PTR [rbp-0x28],rsi
0x140d52251: mov    ecx,r14d
0x140d52254: sub    rsi,rdi
0x140d52257: sar    rsi,0x2
0x140d5225b: test   rsi,rsi
0x140d5225e: je     0x140d52270
0x140d52260: mov    DWORD PTR [rdi],ecx
0x140d52262: inc    ecx
0x140d52264: lea    rdi,[rdi+0x4]
0x140d52268: movsxd rax,ecx
0x140d5226b: cmp    rax,rsi
0x140d5226e: jb     0x140d52260
0x140d52270: mov    rsi,QWORD PTR [rbp+0x48]
0x140d52274: mov    rdx,QWORD PTR [rsi]
0x140d52277: mov    rax,QWORD PTR [rsi+0x8]
0x140d5227b: sub    rax,rdx
0x140d5227e: sar    rax,0x2
0x140d52282: test   rax,rax
0x140d52285: je     0x140d522fb
0x140d52287: mov    rbx,r14
0x140d5228a: nop    WORD PTR [rax+rax*1+0x0]
0x140d52290: movsxd rax,DWORD PTR [rbx+rdx*1]
0x140d52294: test   eax,eax
0x140d52296: js     0x140d522de
0x140d52298: mov    rdi,rax
0x140d5229b: mov    rax,QWORD PTR [rip+0x17c434e]        # 0x1425165f0
0x140d522a2: mov    rdx,QWORD PTR [rip+0x17c433f]        # 0x1425165e8
0x140d522a9: sub    rax,rdx
0x140d522ac: sar    rax,0x3
0x140d522b0: cmp    rdi,rax
0x140d522b3: jae    0x140d522de
0x140d522b5: mov    rdx,QWORD PTR [rdx+rdi*8]
0x140d522b9: add    rdx,0x38
0x140d522bd: lea    rcx,[rbp-0x18]
0x140d522c1: call   0x140d56e60
0x140d522c6: mov    rax,QWORD PTR [rip+0x17c431b]        # 0x1425165e8
0x140d522cd: mov    rdx,QWORD PTR [rax+rdi*8]
0x140d522d1: add    rdx,0x38
0x140d522d5: lea    rcx,[rbp-0x30]
0x140d522d9: call   0x140d56e60
0x140d522de: inc    r14d
0x140d522e1: add    rbx,0x4
0x140d522e5: mov    rdx,QWORD PTR [rsi]
0x140d522e8: mov    rcx,QWORD PTR [rsi+0x8]
0x140d522ec: sub    rcx,rdx
0x140d522ef: sar    rcx,0x2
0x140d522f3: movsxd rax,r14d
0x140d522f6: cmp    rax,rcx
0x140d522f9: jb     0x140d52290
0x140d522fb: lea    rdx,[rbp-0x18]
0x140d522ff: mov    rcx,r12
0x140d52302: call   0x140d506c0
0x140d52307: lea    rdx,[rbp-0x30]
0x140d5230b: mov    rcx,r15
0x140d5230e: call   0x140d506c0
0x140d52313: nop
0x140d52314: lea    rcx,[rbp-0x30]
0x140d52318: call   0x140070d10
0x140d5231d: nop
0x140d5231e: lea    rcx,[rbp-0x18]
0x140d52322: call   0x140070d10
0x140d52327: lea    r11,[rsp+0x50]
0x140d5232c: mov    rbx,QWORD PTR [r11+0x20]
0x140d52330: mov    rsi,QWORD PTR [r11+0x28]
0x140d52334: mov    rdi,QWORD PTR [r11+0x30]
0x140d52338: mov    r12,QWORD PTR [r11+0x38]
0x140d5233c: mov    rsp,r11
0x140d5233f: pop    r15
0x140d52341: pop    r14
0x140d52343: pop    rbp
0x140d52344: ret
