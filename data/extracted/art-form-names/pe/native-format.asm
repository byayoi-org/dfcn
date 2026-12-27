0x140ab0800: mov    QWORD PTR [rsp+0x18],rbx
0x140ab0805: mov    QWORD PTR [rsp+0x20],rsi
0x140ab080a: push   rbp
0x140ab080b: push   rdi
0x140ab080c: push   r12
0x140ab080e: push   r14
0x140ab0810: push   r15
0x140ab0812: mov    rbp,rsp
0x140ab0815: sub    rsp,0x50
0x140ab0819: mov    rax,QWORD PTR [rip+0xe13820]        # 0x1418c4040
0x140ab0820: xor    rax,rsp
0x140ab0823: mov    QWORD PTR [rbp-0x10],rax
0x140ab0827: mov    rsi,rdx
0x140ab082a: mov    rdi,rcx
0x140ab082d: cmp    BYTE PTR [rcx+0x72],0x0
0x140ab0831: je     0x140ab0e7c
0x140ab0837: xor    r12d,r12d
0x140ab083a: mov    r14d,r12d
0x140ab083d: movsxd rax,DWORD PTR [rip+0xe139f0]        # 0x1418c4234
0x140ab0844: cmp    eax,0xa
0x140ab0847: ja     0x140ab0854
0x140ab0849: lea    r14,[rip+0x19090f0]        # 0x1423b9940
0x140ab0850: mov    r14d,DWORD PTR [r14+rax*4]
0x140ab0854: mov    QWORD PTR [rdx+0x10],r12
0x140ab0858: mov    rax,rsi
0x140ab085b: cmp    QWORD PTR [rdx+0x18],0xf
0x140ab0860: jbe    0x140ab0865
0x140ab0862: mov    rax,QWORD PTR [rdx]
0x140ab0865: mov    BYTE PTR [rax],r12b
0x140ab0868: cmp    QWORD PTR [rcx+0x30],r12
0x140ab086c: je     0x140ab08ad
0x140ab086e: test   r14d,0xfffffffd
0x140ab0875: jne    0x140ab08ad
0x140ab0877: mov    dl,0x60
0x140ab0879: mov    rcx,rsi
0x140ab087c: call   0x1400bb140
0x140ab0881: lea    rbx,[rdi+0x20]
0x140ab0885: mov    rdx,rbx
0x140ab0888: cmp    QWORD PTR [rbx+0x18],0xf
0x140ab088d: jbe    0x140ab0892
0x140ab088f: mov    rdx,QWORD PTR [rbx]
0x140ab0892: mov    r8,QWORD PTR [rbx+0x10]
0x140ab0896: mov    rcx,rsi
0x140ab0899: call   0x140070fd0
0x140ab089e: mov    dl,0x27
0x140ab08a0: mov    rcx,rsi
0x140ab08a3: call   0x1400bb140
0x140ab08a8: mov    r15b,0x1
0x140ab08ab: jmp    0x140ab08f5
0x140ab08ad: mov    rdx,rdi
0x140ab08b0: lea    rcx,[rbp-0x30]
0x140ab08b4: call   0x140070b90
0x140ab08b9: nop
0x140ab08ba: lea    rcx,[rbp-0x30]
0x140ab08be: call   0x140549370
0x140ab08c3: lea    rdx,[rbp-0x30]
0x140ab08c7: cmp    QWORD PTR [rbp-0x18],0xf
0x140ab08cc: cmova  rdx,QWORD PTR [rbp-0x30]
0x140ab08d1: mov    r8,QWORD PTR [rbp-0x20]
0x140ab08d5: mov    rcx,rsi
0x140ab08d8: call   0x140070fd0
0x140ab08dd: mov    rbx,QWORD PTR [rdi+0x10]
0x140ab08e1: lea    rcx,[rbp-0x30]
0x140ab08e5: call   0x140070e10
0x140ab08ea: test   rbx,rbx
0x140ab08ed: setne  r15b
0x140ab08f1: lea    rbx,[rdi+0x20]
0x140ab08f5: cmp    QWORD PTR [rdi+0x30],0x0
0x140ab08fa: je     0x140ab095d
0x140ab08fc: cmp    r14d,0x1
0x140ab0900: jne    0x140ab094c
0x140ab0902: test   r15b,r15b
0x140ab0905: je     0x140ab091c
0x140ab0907: mov    r8d,0x1
0x140ab090d: lea    rdx,[rip+0xb580b8]        # 0x1416089cc
0x140ab0914: mov    rcx,rsi
0x140ab0917: call   0x140070fd0
0x140ab091c: mov    dl,0x60
0x140ab091e: mov    rcx,rsi
0x140ab0921: call   0x1400bb140
0x140ab0926: mov    r8,QWORD PTR [rbx+0x10]
0x140ab092a: cmp    QWORD PTR [rbx+0x18],0xf
0x140ab092f: jbe    0x140ab0934
0x140ab0931: mov    rbx,QWORD PTR [rbx]
0x140ab0934: mov    rdx,rbx
0x140ab0937: mov    rcx,rsi
0x140ab093a: call   0x140070fd0
0x140ab093f: mov    dl,0x27
0x140ab0941: mov    rcx,rsi
0x140ab0944: call   0x1400bb140
0x140ab0949: mov    r15b,0x1
0x140ab094c: cmp    QWORD PTR [rdi+0x30],0x0
0x140ab0951: je     0x140ab095d
0x140ab0953: cmp    r14d,0x2
0x140ab0957: je     0x140ab0e7c
0x140ab095d: movsxd rax,DWORD PTR [rdi+0x40]
0x140ab0961: mov    ebx,0xf
0x140ab0966: cmp    eax,0xffffffff
0x140ab0969: jne    0x140ab0974
0x140ab096b: cmp    DWORD PTR [rdi+0x44],eax
0x140ab096e: je     0x140ab0ac1
0x140ab0974: xorps  xmm0,xmm0
0x140ab0977: movups XMMWORD PTR [rbp-0x30],xmm0
0x140ab097b: mov    QWORD PTR [rbp-0x20],r12
0x140ab097f: mov    QWORD PTR [rbp-0x18],rbx
0x140ab0983: mov    BYTE PTR [rbp-0x30],0x0
0x140ab0987: movsxd rcx,DWORD PTR [rdi+0x6c]
0x140ab098b: test   eax,eax
0x140ab098d: js     0x140ab09fa
0x140ab098f: mov    r8,rax
0x140ab0992: mov    rax,QWORD PTR [rip+0x1a65c3f]        # 0x1425165d8
0x140ab0999: sub    rax,QWORD PTR [rip+0x1a65c30]        # 0x1425165d0
0x140ab09a0: sar    rax,0x3
0x140ab09a4: cmp    r8,rax
0x140ab09a7: jae    0x140ab09fa
0x140ab09a9: test   ecx,ecx
0x140ab09ab: js     0x140ab09fa
0x140ab09ad: mov    rax,QWORD PTR [rip+0x1a65c54]        # 0x142516608
0x140ab09b4: mov    rdx,QWORD PTR [rip+0x1a65c45]        # 0x142516600
0x140ab09bb: sub    rax,rdx
0x140ab09be: sar    rax,0x3
0x140ab09c2: cmp    rcx,rax
0x140ab09c5: jae    0x140ab0a01
0x140ab09c7: mov    rax,QWORD PTR [rdx+rcx*8]
0x140ab09cb: mov    r9,QWORD PTR [rax+0x50]
0x140ab09cf: mov    rcx,QWORD PTR [rax+0x58]
0x140ab09d3: sub    rcx,r9
0x140ab09d6: sar    rcx,0x3
0x140ab09da: cmp    rcx,r8
0x140ab09dd: jb     0x140ab0a01
0x140ab09df: mov    rdx,QWORD PTR [r9+r8*8]
0x140ab09e3: mov    r8,QWORD PTR [rdx+0x10]
0x140ab09e7: cmp    QWORD PTR [rdx+0x18],0xf
0x140ab09ec: jbe    0x140ab09f1
0x140ab09ee: mov    rdx,QWORD PTR [rdx]
0x140ab09f1: lea    rcx,[rbp-0x30]
0x140ab09f5: call   0x140070fd0
0x140ab09fa: mov    rdx,QWORD PTR [rip+0x1a65bff]        # 0x142516600
0x140ab0a01: movsxd rcx,DWORD PTR [rdi+0x6c]
0x140ab0a05: movsxd rax,DWORD PTR [rdi+0x44]
0x140ab0a09: test   eax,eax
0x140ab0a0b: js     0x140ab0a71
0x140ab0a0d: mov    r8,rax
0x140ab0a10: mov    rax,QWORD PTR [rip+0x1a65bc1]        # 0x1425165d8
0x140ab0a17: sub    rax,QWORD PTR [rip+0x1a65bb2]        # 0x1425165d0
0x140ab0a1e: sar    rax,0x3
0x140ab0a22: cmp    r8,rax
0x140ab0a25: jae    0x140ab0a71
0x140ab0a27: test   ecx,ecx
0x140ab0a29: js     0x140ab0a71
0x140ab0a2b: mov    rax,QWORD PTR [rip+0x1a65bd6]        # 0x142516608
0x140ab0a32: sub    rax,rdx
0x140ab0a35: sar    rax,0x3
0x140ab0a39: cmp    rcx,rax
0x140ab0a3c: jae    0x140ab0a71
0x140ab0a3e: mov    rax,QWORD PTR [rdx+rcx*8]
0x140ab0a42: mov    rdx,QWORD PTR [rax+0x50]
0x140ab0a46: mov    rcx,QWORD PTR [rax+0x58]
0x140ab0a4a: sub    rcx,rdx
0x140ab0a4d: sar    rcx,0x3
0x140ab0a51: cmp    rcx,r8
0x140ab0a54: jb     0x140ab0a71
0x140ab0a56: mov    rdx,QWORD PTR [rdx+r8*8]
0x140ab0a5a: mov    r8,QWORD PTR [rdx+0x10]
0x140ab0a5e: cmp    QWORD PTR [rdx+0x18],0xf
0x140ab0a63: jbe    0x140ab0a68
0x140ab0a65: mov    rdx,QWORD PTR [rdx]
0x140ab0a68: lea    rcx,[rbp-0x30]
0x140ab0a6c: call   0x140070fd0
0x140ab0a71: cmp    QWORD PTR [rbp-0x20],0x0
0x140ab0a76: je     0x140ab0ab8
0x140ab0a78: test   r15b,r15b
0x140ab0a7b: je     0x140ab0a92
0x140ab0a7d: mov    r8d,0x1
0x140ab0a83: lea    rdx,[rip+0xb57f42]        # 0x1416089cc
0x140ab0a8a: mov    rcx,rsi
0x140ab0a8d: call   0x140070fd0
0x140ab0a92: lea    rcx,[rbp-0x30]
0x140ab0a96: call   0x140549370
0x140ab0a9b: lea    rdx,[rbp-0x30]
0x140ab0a9f: cmp    QWORD PTR [rbp-0x18],0xf
0x140ab0aa4: cmova  rdx,QWORD PTR [rbp-0x30]
0x140ab0aa9: mov    r8,QWORD PTR [rbp-0x20]
0x140ab0aad: mov    rcx,rsi
0x140ab0ab0: call   0x140070fd0
0x140ab0ab5: mov    r15b,0x1
0x140ab0ab8: lea    rcx,[rbp-0x30]
0x140ab0abc: call   0x140070e10
0x140ab0ac1: cmp    DWORD PTR [rdi+0x54],0xffffffff
0x140ab0ac5: jne    0x140ab0ad7
0x140ab0ac7: cmp    DWORD PTR [rdi+0x48],0xffffffff
0x140ab0acb: jne    0x140ab0ad7
0x140ab0acd: cmp    DWORD PTR [rdi+0x4c],0xffffffff
0x140ab0ad1: je     0x140ab0d5a
0x140ab0ad7: xorps  xmm0,xmm0
0x140ab0ada: movups XMMWORD PTR [rbp-0x30],xmm0
0x140ab0ade: mov    QWORD PTR [rbp-0x20],r12
0x140ab0ae2: mov    QWORD PTR [rbp-0x18],rbx
0x140ab0ae6: mov    BYTE PTR [rbp-0x30],0x0
0x140ab0aea: movsxd rcx,DWORD PTR [rdi+0x6c]
0x140ab0aee: movsxd rax,DWORD PTR [rdi+0x48]
0x140ab0af2: test   eax,eax
0x140ab0af4: js     0x140ab0b61
0x140ab0af6: mov    r8,rax
0x140ab0af9: mov    rax,QWORD PTR [rip+0x1a65ad8]        # 0x1425165d8
0x140ab0b00: sub    rax,QWORD PTR [rip+0x1a65ac9]        # 0x1425165d0
0x140ab0b07: sar    rax,0x3
0x140ab0b0b: cmp    r8,rax
0x140ab0b0e: jae    0x140ab0b61
0x140ab0b10: test   ecx,ecx
0x140ab0b12: js     0x140ab0b61
0x140ab0b14: mov    rax,QWORD PTR [rip+0x1a65aed]        # 0x142516608
0x140ab0b1b: mov    rdx,QWORD PTR [rip+0x1a65ade]        # 0x142516600
0x140ab0b22: sub    rax,rdx
0x140ab0b25: sar    rax,0x3
0x140ab0b29: cmp    rcx,rax
0x140ab0b2c: jae    0x140ab0b68
0x140ab0b2e: mov    rax,QWORD PTR [rdx+rcx*8]
0x140ab0b32: mov    r9,QWORD PTR [rax+0x50]
0x140ab0b36: mov    rcx,QWORD PTR [rax+0x58]
0x140ab0b3a: sub    rcx,r9
0x140ab0b3d: sar    rcx,0x3
0x140ab0b41: cmp    rcx,r8
0x140ab0b44: jb     0x140ab0b68
0x140ab0b46: mov    rdx,QWORD PTR [r9+r8*8]
0x140ab0b4a: mov    r8,QWORD PTR [rdx+0x10]
0x140ab0b4e: cmp    QWORD PTR [rdx+0x18],0xf
0x140ab0b53: jbe    0x140ab0b58
0x140ab0b55: mov    rdx,QWORD PTR [rdx]
0x140ab0b58: lea    rcx,[rbp-0x30]
0x140ab0b5c: call   0x140070fd0
0x140ab0b61: mov    rdx,QWORD PTR [rip+0x1a65a98]        # 0x142516600
0x140ab0b68: movsxd rcx,DWORD PTR [rdi+0x6c]
0x140ab0b6c: movsxd rax,DWORD PTR [rdi+0x4c]
0x140ab0b70: test   eax,eax
0x140ab0b72: js     0x140ab0bdf
0x140ab0b74: mov    r8,rax
0x140ab0b77: mov    rax,QWORD PTR [rip+0x1a65a5a]        # 0x1425165d8
0x140ab0b7e: sub    rax,QWORD PTR [rip+0x1a65a4b]        # 0x1425165d0
0x140ab0b85: sar    rax,0x3
0x140ab0b89: cmp    r8,rax
0x140ab0b8c: jae    0x140ab0bdf
0x140ab0b8e: test   ecx,ecx
0x140ab0b90: js     0x140ab0bdf
0x140ab0b92: mov    rax,QWORD PTR [rip+0x1a65a6f]        # 0x142516608
0x140ab0b99: sub    rax,rdx
0x140ab0b9c: sar    rax,0x3
0x140ab0ba0: cmp    rcx,rax
0x140ab0ba3: jae    0x140ab0bdf
0x140ab0ba5: mov    rax,QWORD PTR [rdx+rcx*8]
0x140ab0ba9: mov    r9,QWORD PTR [rax+0x50]
0x140ab0bad: mov    rcx,QWORD PTR [rax+0x58]
0x140ab0bb1: sub    rcx,r9
0x140ab0bb4: sar    rcx,0x3
0x140ab0bb8: cmp    rcx,r8
0x140ab0bbb: jb     0x140ab0bdf
0x140ab0bbd: mov    rdx,QWORD PTR [r9+r8*8]
0x140ab0bc1: mov    r8,QWORD PTR [rdx+0x10]
0x140ab0bc5: cmp    QWORD PTR [rdx+0x18],0xf
0x140ab0bca: jbe    0x140ab0bcf
0x140ab0bcc: mov    rdx,QWORD PTR [rdx]
0x140ab0bcf: lea    rcx,[rbp-0x30]
0x140ab0bd3: call   0x140070fd0
0x140ab0bd8: mov    rdx,QWORD PTR [rip+0x1a65a21]        # 0x142516600
0x140ab0bdf: movsxd rcx,DWORD PTR [rdi+0x6c]
0x140ab0be3: movsxd rax,DWORD PTR [rdi+0x50]
0x140ab0be7: test   eax,eax
0x140ab0be9: js     0x140ab0c56
0x140ab0beb: mov    r8,rax
0x140ab0bee: mov    rax,QWORD PTR [rip+0x1a659e3]        # 0x1425165d8
0x140ab0bf5: sub    rax,QWORD PTR [rip+0x1a659d4]        # 0x1425165d0
0x140ab0bfc: sar    rax,0x3
0x140ab0c00: cmp    r8,rax
0x140ab0c03: jae    0x140ab0c56
0x140ab0c05: test   ecx,ecx
0x140ab0c07: js     0x140ab0c56
0x140ab0c09: mov    rax,QWORD PTR [rip+0x1a659f8]        # 0x142516608
0x140ab0c10: sub    rax,rdx
0x140ab0c13: sar    rax,0x3
0x140ab0c17: cmp    rcx,rax
0x140ab0c1a: jae    0x140ab0c56
0x140ab0c1c: mov    rax,QWORD PTR [rdx+rcx*8]
0x140ab0c20: mov    r9,QWORD PTR [rax+0x50]
0x140ab0c24: mov    rcx,QWORD PTR [rax+0x58]
0x140ab0c28: sub    rcx,r9
0x140ab0c2b: sar    rcx,0x3
0x140ab0c2f: cmp    rcx,r8
0x140ab0c32: jb     0x140ab0c56
0x140ab0c34: mov    rdx,QWORD PTR [r9+r8*8]
0x140ab0c38: mov    r8,QWORD PTR [rdx+0x10]
0x140ab0c3c: cmp    QWORD PTR [rdx+0x18],0xf
0x140ab0c41: jbe    0x140ab0c46
0x140ab0c43: mov    rdx,QWORD PTR [rdx]
0x140ab0c46: lea    rcx,[rbp-0x30]
0x140ab0c4a: call   0x140070fd0
0x140ab0c4f: mov    rdx,QWORD PTR [rip+0x1a659aa]        # 0x142516600
0x140ab0c56: movsxd rcx,DWORD PTR [rdi+0x6c]
0x140ab0c5a: movsxd rax,DWORD PTR [rdi+0x54]
0x140ab0c5e: test   eax,eax
0x140ab0c60: js     0x140ab0ccd
0x140ab0c62: mov    r8,rax
0x140ab0c65: mov    rax,QWORD PTR [rip+0x1a6596c]        # 0x1425165d8
0x140ab0c6c: sub    rax,QWORD PTR [rip+0x1a6595d]        # 0x1425165d0
0x140ab0c73: sar    rax,0x3
0x140ab0c77: cmp    r8,rax
0x140ab0c7a: jae    0x140ab0ccd
0x140ab0c7c: test   ecx,ecx
0x140ab0c7e: js     0x140ab0ccd
0x140ab0c80: mov    rax,QWORD PTR [rip+0x1a65981]        # 0x142516608
0x140ab0c87: sub    rax,rdx
0x140ab0c8a: sar    rax,0x3
0x140ab0c8e: cmp    rcx,rax
0x140ab0c91: jae    0x140ab0ccd
0x140ab0c93: mov    rax,QWORD PTR [rdx+rcx*8]
0x140ab0c97: mov    r9,QWORD PTR [rax+0x50]
0x140ab0c9b: mov    rcx,QWORD PTR [rax+0x58]
0x140ab0c9f: sub    rcx,r9
0x140ab0ca2: sar    rcx,0x3
0x140ab0ca6: cmp    rcx,r8
0x140ab0ca9: jb     0x140ab0ccd
0x140ab0cab: mov    rdx,QWORD PTR [r9+r8*8]
0x140ab0caf: mov    r8,QWORD PTR [rdx+0x10]
0x140ab0cb3: cmp    QWORD PTR [rdx+0x18],0xf
0x140ab0cb8: jbe    0x140ab0cbd
0x140ab0cba: mov    rdx,QWORD PTR [rdx]
0x140ab0cbd: lea    rcx,[rbp-0x30]
0x140ab0cc1: call   0x140070fd0
0x140ab0cc6: mov    rdx,QWORD PTR [rip+0x1a65933]        # 0x142516600
0x140ab0ccd: cmp    QWORD PTR [rbp-0x20],0x0
0x140ab0cd2: je     0x140ab0d1b
0x140ab0cd4: test   r15b,r15b
0x140ab0cd7: je     0x140ab0cee
0x140ab0cd9: mov    r8d,0x1
0x140ab0cdf: lea    rdx,[rip+0xb57ce6]        # 0x1416089cc
0x140ab0ce6: mov    rcx,rsi
0x140ab0ce9: call   0x140070fd0
0x140ab0cee: lea    rcx,[rbp-0x30]
0x140ab0cf2: call   0x140549370
0x140ab0cf7: lea    rdx,[rbp-0x30]
0x140ab0cfb: cmp    QWORD PTR [rbp-0x18],0xf
0x140ab0d00: cmova  rdx,QWORD PTR [rbp-0x30]
0x140ab0d05: mov    r8,QWORD PTR [rbp-0x20]
0x140ab0d09: mov    rcx,rsi
0x140ab0d0c: call   0x140070fd0
0x140ab0d11: mov    r15b,0x1
0x140ab0d14: mov    rdx,QWORD PTR [rip+0x1a658e5]        # 0x142516600
0x140ab0d1b: mov    rax,QWORD PTR [rbp-0x18]
0x140ab0d1f: cmp    rax,0xf
0x140ab0d23: jbe    0x140ab0d61
0x140ab0d25: lea    rdx,[rax+0x1]
0x140ab0d29: mov    rcx,QWORD PTR [rbp-0x30]
0x140ab0d2d: mov    rax,rcx
0x140ab0d30: cmp    rdx,0x1000
0x140ab0d37: jb     0x140ab0d55
0x140ab0d39: add    rdx,0x27
0x140ab0d3d: mov    rcx,QWORD PTR [rcx-0x8]
0x140ab0d41: sub    rax,rcx
0x140ab0d44: add    rax,0xfffffffffffffff8
0x140ab0d48: cmp    rax,0x1f
0x140ab0d4c: jbe    0x140ab0d55
0x140ab0d4e: call   QWORD PTR [rip+0xb54de4]        # 0x141605b38
0x140ab0d54: int3
0x140ab0d55: call   0x1415575f0
0x140ab0d5a: mov    rdx,QWORD PTR [rip+0x1a6589f]        # 0x142516600
0x140ab0d61: movsxd rax,DWORD PTR [rdi+0x58]
0x140ab0d65: cmp    eax,0xffffffff
0x140ab0d68: je     0x140ab0e7c
0x140ab0d6e: xorps  xmm0,xmm0
0x140ab0d71: movups XMMWORD PTR [rbp-0x30],xmm0
0x140ab0d75: mov    QWORD PTR [rbp-0x20],r12
0x140ab0d79: mov    QWORD PTR [rbp-0x18],rbx
0x140ab0d7d: mov    BYTE PTR [rbp-0x30],0x0
0x140ab0d81: movsxd rcx,DWORD PTR [rdi+0x6c]
0x140ab0d85: test   eax,eax
0x140ab0d87: js     0x140ab0e41
0x140ab0d8d: mov    r8,rax
0x140ab0d90: mov    rax,QWORD PTR [rip+0x1a65841]        # 0x1425165d8
0x140ab0d97: sub    rax,QWORD PTR [rip+0x1a65832]        # 0x1425165d0
0x140ab0d9e: sar    rax,0x3
0x140ab0da2: cmp    r8,rax
0x140ab0da5: jae    0x140ab0e41
0x140ab0dab: test   ecx,ecx
0x140ab0dad: js     0x140ab0e41
0x140ab0db3: mov    rax,QWORD PTR [rip+0x1a6584e]        # 0x142516608
0x140ab0dba: sub    rax,rdx
0x140ab0dbd: sar    rax,0x3
0x140ab0dc1: cmp    rcx,rax
0x140ab0dc4: jae    0x140ab0e41
0x140ab0dc6: mov    rax,QWORD PTR [rdx+rcx*8]
0x140ab0dca: mov    rdx,QWORD PTR [rax+0x50]
0x140ab0dce: mov    rcx,QWORD PTR [rax+0x58]
0x140ab0dd2: sub    rcx,rdx
0x140ab0dd5: sar    rcx,0x3
0x140ab0dd9: cmp    rcx,r8
0x140ab0ddc: jb     0x140ab0e41
0x140ab0dde: mov    rdx,QWORD PTR [rdx+r8*8]
0x140ab0de2: mov    r8,QWORD PTR [rdx+0x10]
0x140ab0de6: cmp    QWORD PTR [rdx+0x18],0xf
0x140ab0deb: jbe    0x140ab0df0
0x140ab0ded: mov    rdx,QWORD PTR [rdx]
0x140ab0df0: lea    rcx,[rbp-0x30]
0x140ab0df4: call   0x140070fd0
0x140ab0df9: cmp    QWORD PTR [rbp-0x20],0x0
0x140ab0dfe: je     0x140ab0e3d
0x140ab0e00: test   r15b,r15b
0x140ab0e03: je     0x140ab0e1a
0x140ab0e05: mov    r8d,0x1
0x140ab0e0b: lea    rdx,[rip+0xb57bba]        # 0x1416089cc
0x140ab0e12: mov    rcx,rsi
0x140ab0e15: call   0x140070fd0
0x140ab0e1a: lea    rcx,[rbp-0x30]
0x140ab0e1e: call   0x140549370
0x140ab0e23: lea    rdx,[rbp-0x30]
0x140ab0e27: cmp    QWORD PTR [rbp-0x18],0xf
0x140ab0e2c: cmova  rdx,QWORD PTR [rbp-0x30]
0x140ab0e31: mov    r8,QWORD PTR [rbp-0x20]
0x140ab0e35: mov    rcx,rsi
0x140ab0e38: call   0x140070fd0
0x140ab0e3d: mov    rbx,QWORD PTR [rbp-0x18]
0x140ab0e41: cmp    rbx,0xf
0x140ab0e45: jbe    0x140ab0e7c
0x140ab0e47: lea    rdx,[rbx+0x1]
0x140ab0e4b: mov    rcx,QWORD PTR [rbp-0x30]
0x140ab0e4f: mov    rax,rcx
0x140ab0e52: cmp    rdx,0x1000
0x140ab0e59: jb     0x140ab0e77
0x140ab0e5b: add    rdx,0x27
0x140ab0e5f: mov    rcx,QWORD PTR [rcx-0x8]
0x140ab0e63: sub    rax,rcx
0x140ab0e66: add    rax,0xfffffffffffffff8
0x140ab0e6a: cmp    rax,0x1f
0x140ab0e6e: jbe    0x140ab0e77
0x140ab0e70: call   QWORD PTR [rip+0xb54cc2]        # 0x141605b38
0x140ab0e76: int3
0x140ab0e77: call   0x1415575f0
0x140ab0e7c: mov    rcx,QWORD PTR [rbp-0x10]
0x140ab0e80: xor    rcx,rsp
0x140ab0e83: call   0x1415575d0
0x140ab0e88: lea    r11,[rsp+0x50]
0x140ab0e8d: mov    rbx,QWORD PTR [r11+0x40]
0x140ab0e91: mov    rsi,QWORD PTR [r11+0x48]
0x140ab0e95: mov    rsp,r11
0x140ab0e98: pop    r15
0x140ab0e9a: pop    r14
0x140ab0e9c: pop    r12
0x140ab0e9e: pop    rdi
0x140ab0e9f: pop    rbp
0x140ab0ea0: ret
