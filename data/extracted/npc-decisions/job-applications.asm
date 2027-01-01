; Candidate slots, worker bound and resetting posting counts  [0x140d289bd, 0x140d28ae3)
   140d289bd:	81 a7 10 01 00 00 ff ef ff ff                   	and    DWORD PTR [rdi+0x110],0xffffefff
   140d289c7:	4a 89 bc fd 80 31 00 00                         	mov    QWORD PTR [rbp+r15*8+0x3180],rdi
   140d289cf:	4c 89 2e                                        	mov    QWORD PTR [rsi],r13
   140d289d2:	49 c7 06 00 00 00 00                            	mov    QWORD PTR [r14],0x0
   140d289d9:	44 89 6e 08                                     	mov    DWORD PTR [rsi+0x8],r13d
   140d289dd:	41 c7 46 08 00 00 00 00                         	mov    DWORD PTR [r14+0x8],0x0
   140d289e5:	48 83 c6 0c                                     	add    rsi,0xc
   140d289e9:	49 83 c6 0c                                     	add    r14,0xc
   140d289ed:	41 ff c4                                        	inc    r12d
   140d289f0:	49 ff c7                                        	inc    r15
   140d289f3:	49 81 ff f4 01 00 00                            	cmp    r15,0x1f4
   140d289fa:	7d 35                                           	jge    0x140d28a31
   140d289fc:	48 8d 8d 80 00 00 00                            	lea    rcx,[rbp+0x80]
   140d28a03:	e8 b8 79 34 ff                                  	call   0x1400703c0
   140d28a08:	4c 8d 85 b8 00 00 00                            	lea    r8,[rbp+0xb8]
   140d28a0f:	48 8d 55 80                                     	lea    rdx,[rbp-0x80]
   140d28a13:	48 8d 8d 80 00 00 00                            	lea    rcx,[rbp+0x80]
   140d28a1a:	e8 c1 79 34 ff                                  	call   0x1400703e0
   140d28a1f:	33 d2                                           	xor    edx,edx
   140d28a21:	0f b6 08                                        	movzx  ecx,BYTE PTR [rax]
   140d28a24:	e8 47 e3 33 ff                                  	call   0x140066d70
   140d28a29:	84 c0                                           	test   al,al
   140d28a2b:	0f 85 ff fc ff ff                               	jne    0x140d28730
   140d28a31:	45 85 e4                                        	test   r12d,r12d
   140d28a34:	0f 84 cc 7b 00 00                               	je     0x140d30606
   140d28a3a:	4c 8b 7c 24 78                                  	mov    r15,QWORD PTR [rsp+0x78]
   140d28a3f:	49 8d 8f f8 4c 01 00                            	lea    rcx,[r15+0x14cf8]
   140d28a46:	e8 f5 45 ff ff                                  	call   0x140d1d040
   140d28a4b:	48 8d 55 68                                     	lea    rdx,[rbp+0x68]
   140d28a4f:	49 8d 8f e0 4c 01 00                            	lea    rcx,[r15+0x14ce0]
   140d28a56:	e8 a5 7d 34 ff                                  	call   0x140070800
   140d28a5b:	48 8d 95 88 00 00 00                            	lea    rdx,[rbp+0x88]
   140d28a62:	49 8d 8f e0 4c 01 00                            	lea    rcx,[r15+0x14ce0]
   140d28a69:	e8 82 7d 34 ff                                  	call   0x1400707f0
   140d28a6e:	4c 8d 85 88 00 00 00                            	lea    r8,[rbp+0x88]
   140d28a75:	48 8d 55 80                                     	lea    rdx,[rbp-0x80]
   140d28a79:	48 8d 4d 68                                     	lea    rcx,[rbp+0x68]
   140d28a7d:	e8 5e 79 34 ff                                  	call   0x1400703e0
   140d28a82:	33 d2                                           	xor    edx,edx
   140d28a84:	0f b6 08                                        	movzx  ecx,BYTE PTR [rax]
   140d28a87:	e8 e4 e2 33 ff                                  	call   0x140066d70
   140d28a8c:	84 c0                                           	test   al,al
   140d28a8e:	74 53                                           	je     0x140d28ae3
   140d28a90:	48 8d 4d 68                                     	lea    rcx,[rbp+0x68]
   140d28a94:	e8 37 79 34 ff                                  	call   0x1400703d0
   140d28a99:	48 8b 08                                        	mov    rcx,QWORD PTR [rax]
   140d28a9c:	f6 41 10 01                                     	test   BYTE PTR [rcx+0x10],0x1
   140d28aa0:	75 16                                           	jne    0x140d28ab8
   140d28aa2:	48 8b 41 08                                     	mov    rax,QWORD PTR [rcx+0x8]
   140d28aa6:	48 85 c0                                        	test   rax,rax
   140d28aa9:	74 0d                                           	je     0x140d28ab8
   140d28aab:	f6 40 2c 02                                     	test   BYTE PTR [rax+0x2c],0x2
   140d28aaf:	75 07                                           	jne    0x140d28ab8
   140d28ab1:	c7 41 14 00 00 00 00                            	mov    DWORD PTR [rcx+0x14],0x0
   140d28ab8:	48 8d 4d 68                                     	lea    rcx,[rbp+0x68]
   140d28abc:	e8 ff 78 34 ff                                  	call   0x1400703c0
   140d28ac1:	4c 8d 85 88 00 00 00                            	lea    r8,[rbp+0x88]
   140d28ac8:	48 8d 55 80                                     	lea    rdx,[rbp-0x80]
   140d28acc:	48 8d 4d 68                                     	lea    rcx,[rbp+0x68]
   140d28ad0:	e8 0b 79 34 ff                                  	call   0x1400703e0
   140d28ad5:	33 d2                                           	xor    edx,edx
   140d28ad7:	0f b6 08                                        	movzx  ecx,BYTE PTR [rax]
   140d28ada:	e8 91 e2 33 ff                                  	call   0x140066d70
   140d28adf:	84 c0                                           	test   al,al
   140d28ae1:	75 ad                                           	jne    0x140d28a90

; Job switch and GatherPlants eligibility, scoring and top three  [0x140d28b86, 0x140d28f64)
   140d28b86:	49 0f bf 56 14                                  	movsx  rdx,WORD PTR [r14+0x14]
   140d28b8b:	81 fa e3 00 00 00                               	cmp    edx,0xe3
   140d28b91:	0f 87 32 3e 00 00                               	ja     0x140d2c9c9
   140d28b97:	0f b6 84 16 70 06 d3 00                         	movzx  eax,BYTE PTR [rsi+rdx*1+0xd30670]
   140d28b9f:	8b 8c 86 40 06 d3 00                            	mov    ecx,DWORD PTR [rsi+rax*4+0xd30640]
   140d28ba6:	48 03 ce                                        	add    rcx,rsi
   140d28ba9:	ff e1                                           	jmp    rcx
   140d28bab:	45 0f bf 66 1c                                  	movsx  r12d,WORD PTR [r14+0x1c]
   140d28bb0:	45 0f bf 6e 1e                                  	movsx  r13d,WORD PTR [r14+0x1e]
   140d28bb5:	41 0f bf 7e 20                                  	movsx  edi,WORD PTR [r14+0x20]
   140d28bba:	66 89 7c 24 64                                  	mov    WORD PTR [rsp+0x64],di
   140d28bbf:	c7 44 24 68 03 00 00 00                         	mov    DWORD PTR [rsp+0x68],0x3
   140d28bc7:	44 0f b7 cf                                     	movzx  r9d,di
   140d28bcb:	45 0f b7 c5                                     	movzx  r8d,r13w
   140d28bcf:	41 0f b7 d4                                     	movzx  edx,r12w
   140d28bd3:	48 8d 0d 76 17 6d 01                            	lea    rcx,[rip+0x16d1776]        # 0x1423fa350  ; world
   140d28bda:	e8 71 60 7c 00                                  	call   0x1414eec50
   140d28bdf:	4c 8b c0                                        	mov    r8,rax
   140d28be2:	48 85 c0                                        	test   rax,rax
   140d28be5:	74 52                                           	je     0x140d28c39
   140d28be7:	41 0f bf 4e 1c                                  	movsx  ecx,WORD PTR [r14+0x1c]
   140d28bec:	81 e1 0f 00 00 80                               	and    ecx,0x8000000f
   140d28bf2:	7d 07                                           	jge    0x140d28bfb
   140d28bf4:	ff c9                                           	dec    ecx
   140d28bf6:	83 c9 f0                                        	or     ecx,0xfffffff0
   140d28bf9:	ff c1                                           	inc    ecx
   140d28bfb:	48 63 d1                                        	movsxd rdx,ecx
   140d28bfe:	48 c1 e2 04                                     	shl    rdx,0x4
   140d28c02:	41 0f bf 46 1e                                  	movsx  eax,WORD PTR [r14+0x1e]
   140d28c07:	25 0f 00 00 80                                  	and    eax,0x8000000f
   140d28c0c:	7d 07                                           	jge    0x140d28c15
   140d28c0e:	ff c8                                           	dec    eax
   140d28c10:	83 c8 f0                                        	or     eax,0xfffffff0
   140d28c13:	ff c0                                           	inc    eax
   140d28c15:	48 98                                           	cdqe
   140d28c17:	48 03 d0                                        	add    rdx,rax
   140d28c1a:	b8 d3 4d 62 10                                  	mov    eax,0x10624dd3
   140d28c1f:	41 f7 6c 90 08                                  	imul   DWORD PTR [r8+rdx*4+0x8]
   140d28c24:	c1 fa 06                                        	sar    edx,0x6
   140d28c27:	8b c2                                           	mov    eax,edx
   140d28c29:	c1 e8 1f                                        	shr    eax,0x1f
   140d28c2c:	03 d0                                           	add    edx,eax
   140d28c2e:	bb 07 00 00 00                                  	mov    ebx,0x7
   140d28c33:	2b da                                           	sub    ebx,edx
   140d28c35:	89 5c 24 68                                     	mov    DWORD PTR [rsp+0x68],ebx
   140d28c39:	c6 85 10 01 00 00 00                            	mov    BYTE PTR [rbp+0x110],0x0
   140d28c40:	c6 85 85 02 00 00 00                            	mov    BYTE PTR [rbp+0x285],0x0
   140d28c47:	c7 44 24 28 00 00 00 00                         	mov    DWORD PTR [rsp+0x28],0x0
   140d28c4f:	c6 44 24 20 00                                  	mov    BYTE PTR [rsp+0x20],0x0
   140d28c54:	44 0f b7 cf                                     	movzx  r9d,di
   140d28c58:	45 0f b7 c5                                     	movzx  r8d,r13w
   140d28c5c:	41 0f b7 d4                                     	movzx  edx,r12w
   140d28c60:	49 8b cf                                        	mov    rcx,r15
   140d28c63:	e8 c8 29 7a 00                                  	call   0x1414cb630
   140d28c68:	84 c0                                           	test   al,al
   140d28c6a:	0f 84 ae 00 00 00                               	je     0x140d28d1e
   140d28c70:	c6 85 10 01 00 00 01                            	mov    BYTE PTR [rbp+0x110],0x1
   140d28c77:	44 0f b7 cf                                     	movzx  r9d,di
   140d28c7b:	45 0f b7 c5                                     	movzx  r8d,r13w
   140d28c7f:	41 0f b7 d4                                     	movzx  edx,r12w
   140d28c83:	49 8b cf                                        	mov    rcx,r15
   140d28c86:	e8 b5 3a 3e ff                                  	call   0x14010c740
   140d28c8b:	8b d8                                           	mov    ebx,eax
   140d28c8d:	48 0f be 95 85 02 00 00                         	movsx  rdx,BYTE PTR [rbp+0x285]
   140d28c95:	48 8d 8d 14 01 00 00                            	lea    rcx,[rbp+0x114]
   140d28c9c:	e8 df 46 41 ff                                  	call   0x14013d380
   140d28ca1:	33 d2                                           	xor    edx,edx
   140d28ca3:	48 8b c8                                        	mov    rcx,rax
   140d28ca6:	e8 65 7b 34 ff                                  	call   0x140070810
   140d28cab:	89 18                                           	mov    DWORD PTR [rax],ebx
   140d28cad:	48 0f be 95 85 02 00 00                         	movsx  rdx,BYTE PTR [rbp+0x285]
   140d28cb5:	48 8d 8d 14 01 00 00                            	lea    rcx,[rbp+0x114]
   140d28cbc:	e8 bf 46 41 ff                                  	call   0x14013d380
   140d28cc1:	ba 01 00 00 00                                  	mov    edx,0x1
   140d28cc6:	48 8b c8                                        	mov    rcx,rax
   140d28cc9:	e8 42 7b 34 ff                                  	call   0x140070810
   140d28cce:	44 89 20                                        	mov    DWORD PTR [rax],r12d
   140d28cd1:	48 0f be 95 85 02 00 00                         	movsx  rdx,BYTE PTR [rbp+0x285]
   140d28cd9:	48 8d 8d 14 01 00 00                            	lea    rcx,[rbp+0x114]
   140d28ce0:	e8 9b 46 41 ff                                  	call   0x14013d380
   140d28ce5:	ba 02 00 00 00                                  	mov    edx,0x2
   140d28cea:	48 8b c8                                        	mov    rcx,rax
   140d28ced:	e8 1e 7b 34 ff                                  	call   0x140070810
   140d28cf2:	44 89 28                                        	mov    DWORD PTR [rax],r13d
   140d28cf5:	48 0f be 95 85 02 00 00                         	movsx  rdx,BYTE PTR [rbp+0x285]
   140d28cfd:	48 8d 8d 14 01 00 00                            	lea    rcx,[rbp+0x114]
   140d28d04:	e8 77 46 41 ff                                  	call   0x14013d380
   140d28d09:	ba 03 00 00 00                                  	mov    edx,0x3
   140d28d0e:	48 8b c8                                        	mov    rcx,rax
   140d28d11:	e8 fa 7a 34 ff                                  	call   0x140070810
   140d28d16:	89 38                                           	mov    DWORD PTR [rax],edi
   140d28d18:	fe 85 85 02 00 00                               	inc    BYTE PTR [rbp+0x285]
   140d28d1e:	80 bd 10 01 00 00 00                            	cmp    BYTE PTR [rbp+0x110],0x0
   140d28d25:	0f 84 34 02 00 00                               	je     0x140d28f5f
   140d28d2b:	45 33 ff                                        	xor    r15d,r15d
   140d28d2e:	48 8b 5c 24 70                                  	mov    rbx,QWORD PTR [rsp+0x70]
   140d28d33:	48 85 db                                        	test   rbx,rbx
   140d28d36:	0f 8e b1 48 00 00                               	jle    0x140d2d5ed
   140d28d3c:	45 33 f6                                        	xor    r14d,r14d
   140d28d3f:	90                                              	nop
   140d28d40:	4a 8b b4 fd 80 31 00 00                         	mov    rsi,QWORD PTR [rbp+r15*8+0x3180]
   140d28d48:	48 83 be d8 04 00 00 00                         	cmp    QWORD PTR [rsi+0x4d8],0x0
   140d28d50:	74 11                                           	je     0x140d28d63
   140d28d52:	48 8b 45 a8                                     	mov    rax,QWORD PTR [rbp-0x58]
   140d28d56:	f7 40 2c 00 00 04 00                            	test   DWORD PTR [rax+0x2c],0x40000
   140d28d5d:	0f 84 e7 01 00 00                               	je     0x140d28f4a
   140d28d63:	80 be e0 0a 00 00 00                            	cmp    BYTE PTR [rsi+0xae0],0x0
   140d28d6a:	0f 84 da 01 00 00                               	je     0x140d28f4a
   140d28d70:	c6 44 24 20 01                                  	mov    BYTE PTR [rsp+0x20],0x1
   140d28d75:	44 0f b7 cf                                     	movzx  r9d,di
   140d28d79:	45 0f b7 c5                                     	movzx  r8d,r13w
   140d28d7d:	41 0f b7 d4                                     	movzx  edx,r12w
   140d28d81:	48 8b ce                                        	mov    rcx,rsi
   140d28d84:	e8 27 7f 69 00                                  	call   0x1413c0cb0
   140d28d89:	84 c0                                           	test   al,al
   140d28d8b:	0f 84 b9 01 00 00                               	je     0x140d28f4a
   140d28d91:	32 c0                                           	xor    al,al
   140d28d93:	88 85 84 02 00 00                               	mov    BYTE PTR [rbp+0x284],al
   140d28d99:	0f b6 8d 85 02 00 00                            	movzx  ecx,BYTE PTR [rbp+0x285]
   140d28da0:	84 c9                                           	test   cl,cl
   140d28da2:	7e 74                                           	jle    0x140d28e18
   140d28da4:	0f 1f 40 00                                     	nop    DWORD PTR [rax+0x0]
   140d28da8:	0f 1f 84 00 00 00 00 00                         	nop    DWORD PTR [rax+rax*1+0x0]
   140d28db0:	48 0f be d0                                     	movsx  rdx,al
   140d28db4:	48 8d 8d 14 01 00 00                            	lea    rcx,[rbp+0x114]
   140d28dbb:	e8 c0 45 41 ff                                  	call   0x14013d380
   140d28dc0:	48 8b f8                                        	mov    rdi,rax
   140d28dc3:	44 0f b7 8e ac 00 00 00                         	movzx  r9d,WORD PTR [rsi+0xac]
   140d28dcb:	44 0f b7 86 aa 00 00 00                         	movzx  r8d,WORD PTR [rsi+0xaa]
   140d28dd3:	0f b7 96 a8 00 00 00                            	movzx  edx,WORD PTR [rsi+0xa8]
   140d28dda:	48 8b 4c 24 78                                  	mov    rcx,QWORD PTR [rsp+0x78]
   140d28ddf:	e8 5c 39 3e ff                                  	call   0x14010c740
   140d28de4:	8b d8                                           	mov    ebx,eax
   140d28de6:	33 d2                                           	xor    edx,edx
   140d28de8:	48 8b cf                                        	mov    rcx,rdi
   140d28deb:	e8 20 7a 34 ff                                  	call   0x140070810
   140d28df0:	0f b6 8d 85 02 00 00                            	movzx  ecx,BYTE PTR [rbp+0x285]
   140d28df7:	39 18                                           	cmp    DWORD PTR [rax],ebx
   140d28df9:	0f b6 85 84 02 00 00                            	movzx  eax,BYTE PTR [rbp+0x284]
   140d28e00:	74 0c                                           	je     0x140d28e0e
   140d28e02:	fe c0                                           	inc    al
   140d28e04:	88 85 84 02 00 00                               	mov    BYTE PTR [rbp+0x284],al
   140d28e0a:	3a c1                                           	cmp    al,cl
   140d28e0c:	7c a2                                           	jl     0x140d28db0
   140d28e0e:	48 8b 5c 24 70                                  	mov    rbx,QWORD PTR [rsp+0x70]
   140d28e13:	0f b7 7c 24 64                                  	movzx  edi,WORD PTR [rsp+0x64]
   140d28e18:	3a c1                                           	cmp    al,cl
   140d28e1a:	0f 84 2a 01 00 00                               	je     0x140d28f4a
   140d28e20:	44 0f b7 86 ac 00 00 00                         	movzx  r8d,WORD PTR [rsi+0xac]
   140d28e28:	66 44 2b c7                                     	sub    r8w,di
   140d28e2c:	0f b7 96 aa 00 00 00                            	movzx  edx,WORD PTR [rsi+0xaa]
   140d28e33:	66 41 2b d5                                     	sub    dx,r13w
   140d28e37:	0f b7 8e a8 00 00 00                            	movzx  ecx,WORD PTR [rsi+0xa8]
   140d28e3e:	66 41 2b cc                                     	sub    cx,r12w
   140d28e42:	e8 f9 8c cd ff                                  	call   0x140a01b40
   140d28e47:	0f bf d0                                        	movsx  edx,ax
   140d28e4a:	4c 8b 4d 48                                     	mov    r9,QWORD PTR [rbp+0x48]
   140d28e4e:	45 8b 41 14                                     	mov    r8d,DWORD PTR [r9+0x14]
   140d28e52:	b8 e8 03 00 00                                  	mov    eax,0x3e8
   140d28e57:	41 2b c0                                        	sub    eax,r8d
   140d28e5a:	8d 0c 80                                        	lea    ecx,[rax+rax*4]
   140d28e5d:	03 c9                                           	add    ecx,ecx
   140d28e5f:	2b ca                                           	sub    ecx,edx
   140d28e61:	48 8b 45 a8                                     	mov    rax,QWORD PTR [rbp-0x58]
   140d28e65:	f7 40 2c 00 00 04 00                            	test   DWORD PTR [rax+0x2c],0x40000
   140d28e6c:	8d 91 00 2d 31 01                               	lea    edx,[rcx+0x1312d00]
   140d28e72:	0f 44 d1                                        	cmove  edx,ecx
   140d28e75:	85 d2                                           	test   edx,edx
   140d28e77:	0f 88 cd 00 00 00                               	js     0x140d28f4a
   140d28e7d:	69 4c 24 68 e8 03 00 00                         	imul   ecx,DWORD PTR [rsp+0x68],0x3e8
   140d28e85:	03 ca                                           	add    ecx,edx
   140d28e87:	8d 51 14                                        	lea    edx,[rcx+0x14]
   140d28e8a:	66 83 be a0 00 00 00 67                         	cmp    WORD PTR [rsi+0xa0],0x67
   140d28e92:	0f 45 d1                                        	cmovne edx,ecx
   140d28e95:	42 8b 8c 35 a4 02 00 00                         	mov    ecx,DWORD PTR [rbp+r14*1+0x2a4]
   140d28e9d:	42 39 94 35 a0 02 00 00                         	cmp    DWORD PTR [rbp+r14*1+0x2a0],edx
   140d28ea5:	7d 4d                                           	jge    0x140d28ef4
   140d28ea7:	42 8b 84 35 14 1a 00 00                         	mov    eax,DWORD PTR [rbp+r14*1+0x1a14]
   140d28eaf:	42 89 84 35 18 1a 00 00                         	mov    DWORD PTR [rbp+r14*1+0x1a18],eax
   140d28eb7:	42 89 8c 35 a8 02 00 00                         	mov    DWORD PTR [rbp+r14*1+0x2a8],ecx
   140d28ebf:	42 8b 84 35 10 1a 00 00                         	mov    eax,DWORD PTR [rbp+r14*1+0x1a10]
   140d28ec7:	42 89 84 35 14 1a 00 00                         	mov    DWORD PTR [rbp+r14*1+0x1a14],eax
   140d28ecf:	42 8b 84 35 a0 02 00 00                         	mov    eax,DWORD PTR [rbp+r14*1+0x2a0]
   140d28ed7:	42 89 84 35 a4 02 00 00                         	mov    DWORD PTR [rbp+r14*1+0x2a4],eax
   140d28edf:	41 8b 01                                        	mov    eax,DWORD PTR [r9]
   140d28ee2:	42 89 84 35 10 1a 00 00                         	mov    DWORD PTR [rbp+r14*1+0x1a10],eax
   140d28eea:	42 89 94 35 a0 02 00 00                         	mov    DWORD PTR [rbp+r14*1+0x2a0],edx
   140d28ef2:	eb 4e                                           	jmp    0x140d28f42
   140d28ef4:	3b ca                                           	cmp    ecx,edx
   140d28ef6:	7d 2d                                           	jge    0x140d28f25
   140d28ef8:	42 8b 84 35 14 1a 00 00                         	mov    eax,DWORD PTR [rbp+r14*1+0x1a14]
   140d28f00:	42 89 84 35 18 1a 00 00                         	mov    DWORD PTR [rbp+r14*1+0x1a18],eax
   140d28f08:	42 89 8c 35 a8 02 00 00                         	mov    DWORD PTR [rbp+r14*1+0x2a8],ecx
   140d28f10:	41 8b 01                                        	mov    eax,DWORD PTR [r9]
   140d28f13:	42 89 84 35 14 1a 00 00                         	mov    DWORD PTR [rbp+r14*1+0x1a14],eax
   140d28f1b:	42 89 94 35 a4 02 00 00                         	mov    DWORD PTR [rbp+r14*1+0x2a4],edx
   140d28f23:	eb 1d                                           	jmp    0x140d28f42
   140d28f25:	42 39 94 35 a8 02 00 00                         	cmp    DWORD PTR [rbp+r14*1+0x2a8],edx
   140d28f2d:	7d 1b                                           	jge    0x140d28f4a
   140d28f2f:	41 8b 01                                        	mov    eax,DWORD PTR [r9]
   140d28f32:	42 89 84 35 18 1a 00 00                         	mov    DWORD PTR [rbp+r14*1+0x1a18],eax
   140d28f3a:	42 89 94 35 a8 02 00 00                         	mov    DWORD PTR [rbp+r14*1+0x2a8],edx
   140d28f42:	41 8d 40 01                                     	lea    eax,[r8+0x1]
   140d28f46:	41 89 41 14                                     	mov    DWORD PTR [r9+0x14],eax
   140d28f4a:	49 ff c7                                        	inc    r15
   140d28f4d:	49 83 c6 0c                                     	add    r14,0xc
   140d28f51:	4c 3b fb                                        	cmp    r15,rbx
   140d28f54:	0f 8c e6 fd ff ff                               	jl     0x140d28d40
   140d28f5a:	4c 8b 7c 24 78                                  	mov    r15,QWORD PTR [rsp+0x78]
   140d28f5f:	4c 8b 64 24 70                                  	mov    r12,QWORD PTR [rsp+0x70]

; Horizontal distance truncated plus absolute Z difference  [0x140a01b40, 0x140a01b8c)
   140a01b40:	40 53                                           	rex push rbx
   140a01b42:	48 83 ec 20                                     	sub    rsp,0x20
   140a01b46:	0f bf c1                                        	movsx  eax,cx
   140a01b49:	0f 57 c0                                        	xorps  xmm0,xmm0
   140a01b4c:	0f af c0                                        	imul   eax,eax
   140a01b4f:	0f bf ca                                        	movsx  ecx,dx
   140a01b52:	0f af c9                                        	imul   ecx,ecx
   140a01b55:	41 0f bf d8                                     	movsx  ebx,r8w
   140a01b59:	03 c8                                           	add    ecx,eax
   140a01b5b:	66 0f 6e c9                                     	movd   xmm1,ecx
   140a01b5f:	0f 5b c9                                        	cvtdq2ps xmm1,xmm1
   140a01b62:	0f 2e c1                                        	ucomiss xmm0,xmm1
   140a01b65:	77 09                                           	ja     0x140a01b70
   140a01b67:	0f 57 c0                                        	xorps  xmm0,xmm0
   140a01b6a:	f3 0f 51 c1                                     	sqrtss xmm0,xmm1
   140a01b6e:	eb 08                                           	jmp    0x140a01b78
   140a01b70:	0f 28 c1                                        	movaps xmm0,xmm1
   140a01b73:	e8 7e 72 b5 00                                  	call   0x141558df6
   140a01b78:	f3 0f 2c c0                                     	cvttss2si eax,xmm0
   140a01b7c:	8b d3                                           	mov    edx,ebx
   140a01b7e:	f7 da                                           	neg    edx
   140a01b80:	0f 48 d3                                        	cmovs  edx,ebx
   140a01b83:	66 03 c2                                        	add    ax,dx
   140a01b86:	48 83 c4 20                                     	add    rsp,0x20
   140a01b8a:	5b                                              	pop    rbx
   140a01b8b:	c3                                              	ret

; Enqueue applications, read heap root and dispatch job type  [0x140d28fb0, 0x140d290f7)
   140d28fb0:	48 8b b4 fd 80 31 00 00                         	mov    rsi,QWORD PTR [rbp+rdi*8+0x3180]
   140d28fb8:	44 8b 84 1d 10 1a 00 00                         	mov    r8d,DWORD PTR [rbp+rbx*1+0x1a10]
   140d28fc0:	41 83 f8 ff                                     	cmp    r8d,0xffffffff
   140d28fc4:	74 17                                           	je     0x140d28fdd
   140d28fc6:	44 8b 8c 1d a0 02 00 00                         	mov    r9d,DWORD PTR [rbp+rbx*1+0x2a0]
   140d28fce:	48 8b d6                                        	mov    rdx,rsi
   140d28fd1:	48 8d 0d 70 60 6e 01                            	lea    rcx,[rip+0x16e6070]        # 0x14240f048  ; world.jobs.job_application_heap
   140d28fd8:	e8 73 40 ff ff                                  	call   0x140d1d050
   140d28fdd:	44 8b 84 1d 14 1a 00 00                         	mov    r8d,DWORD PTR [rbp+rbx*1+0x1a14]
   140d28fe5:	41 83 f8 ff                                     	cmp    r8d,0xffffffff
   140d28fe9:	74 17                                           	je     0x140d29002
   140d28feb:	44 8b 8c 1d a4 02 00 00                         	mov    r9d,DWORD PTR [rbp+rbx*1+0x2a4]
   140d28ff3:	48 8b d6                                        	mov    rdx,rsi
   140d28ff6:	48 8d 0d 4b 60 6e 01                            	lea    rcx,[rip+0x16e604b]        # 0x14240f048  ; world.jobs.job_application_heap
   140d28ffd:	e8 4e 40 ff ff                                  	call   0x140d1d050
   140d29002:	44 8b 84 1d 18 1a 00 00                         	mov    r8d,DWORD PTR [rbp+rbx*1+0x1a18]
   140d2900a:	41 83 f8 ff                                     	cmp    r8d,0xffffffff
   140d2900e:	74 17                                           	je     0x140d29027
   140d29010:	44 8b 8c 1d a8 02 00 00                         	mov    r9d,DWORD PTR [rbp+rbx*1+0x2a8]
   140d29018:	48 8b d6                                        	mov    rdx,rsi
   140d2901b:	48 8d 0d 26 60 6e 01                            	lea    rcx,[rip+0x16e6026]        # 0x14240f048  ; world.jobs.job_application_heap
   140d29022:	e8 29 40 ff ff                                  	call   0x140d1d050
   140d29027:	48 ff c7                                        	inc    rdi
   140d2902a:	48 83 c3 0c                                     	add    rbx,0xc
   140d2902e:	49 3b fc                                        	cmp    rdi,r12
   140d29031:	0f 8c 79 ff ff ff                               	jl     0x140d28fb0
   140d29037:	41 83 bf f8 c9 01 00 00                         	cmp    DWORD PTR [r15+0x1c9f8],0x0
   140d2903f:	0f 8e c1 75 00 00                               	jle    0x140d30606
   140d29045:	49 8d 8f e0 4c 01 00                            	lea    rcx,[r15+0x14ce0]
   140d2904c:	48 89 8d 90 00 00 00                            	mov    QWORD PTR [rbp+0x90],rcx
   140d29053:	4d 8d af f8 4c 01 00                            	lea    r13,[r15+0x14cf8]
   140d2905a:	4c 89 6d 58                                     	mov    QWORD PTR [rbp+0x58],r13
   140d2905e:	44 0f b7 75 b8                                  	movzx  r14d,WORD PTR [rbp-0x48]
   140d29063:	66 44 89 74 24 62                               	mov    WORD PTR [rsp+0x62],r14w
   140d29069:	0f b7 75 b8                                     	movzx  esi,WORD PTR [rbp-0x48]
   140d2906d:	66 89 75 a0                                     	mov    WORD PTR [rbp-0x60],si
   140d29071:	49 8b 45 00                                     	mov    rax,QWORD PTR [r13+0x0]
   140d29075:	48 85 c0                                        	test   rax,rax
   140d29078:	0f 84 69 75 00 00                               	je     0x140d305e7
   140d2907e:	f7 80 10 01 00 00 00 10 00 00                   	test   DWORD PTR [rax+0x110],0x1000
   140d29088:	0f 85 59 75 00 00                               	jne    0x140d305e7
   140d2908e:	49 63 55 08                                     	movsxd rdx,DWORD PTR [r13+0x8]
   140d29092:	e8 49 77 34 ff                                  	call   0x1400707e0
   140d29097:	48 8b 30                                        	mov    rsi,QWORD PTR [rax]
   140d2909a:	48 89 b5 98 00 00 00                            	mov    QWORD PTR [rbp+0x98],rsi
   140d290a1:	4c 8b 66 08                                     	mov    r12,QWORD PTR [rsi+0x8]
   140d290a5:	4c 89 65 88                                     	mov    QWORD PTR [rbp-0x78],r12
   140d290a9:	4d 85 e4                                        	test   r12,r12
   140d290ac:	0f 84 22 75 00 00                               	je     0x140d305d4
   140d290b2:	48 c7 c7 ff ff ff ff                            	mov    rdi,0xffffffffffffffff
   140d290b9:	41 89 7c 24 10                                  	mov    DWORD PTR [r12+0x10],edi
   140d290be:	f6 46 10 01                                     	test   BYTE PTR [rsi+0x10],0x1
   140d290c2:	0f 85 0c 75 00 00                               	jne    0x140d305d4
   140d290c8:	49 0f bf 54 24 14                               	movsx  rdx,WORD PTR [r12+0x14]
   140d290ce:	81 fa e3 00 00 00                               	cmp    edx,0xe3
   140d290d4:	0f 87 c9 6c 00 00                               	ja     0x140d2fda3
   140d290da:	4c 8d 05 1f 6f 2d ff                            	lea    r8,[rip+0xffffffffff2d6f1f]        # 0x140000000
   140d290e1:	41 0f b6 84 10 80 07 d3 00                      	movzx  eax,BYTE PTR [r8+rdx*1+0xd30780]
   140d290ea:	41 8b 8c 80 54 07 d3 00                         	mov    ecx,DWORD PTR [r8+rax*4+0xd30754]
   140d290f2:	49 03 c8                                        	add    rcx,r8
   140d290f5:	ff e1                                           	jmp    rcx

; Shared application heap insertion  [0x140d1d050, 0x140d1d0bd)
   140d1d050:	4c 8b d1                                        	mov    r10,rcx
   140d1d053:	48 63 89 00 7d 00 00                            	movsxd rcx,DWORD PTR [rcx+0x7d00]
   140d1d05a:	81 f9 d0 07 00 00                               	cmp    ecx,0x7d0
   140d1d060:	7d 5a                                           	jge    0x140d1d0bc
   140d1d062:	48 8b c1                                        	mov    rax,rcx
   140d1d065:	48 03 c0                                        	add    rax,rax
   140d1d068:	49 89 14 c2                                     	mov    QWORD PTR [r10+rax*8],rdx
   140d1d06c:	45 89 44 c2 08                                  	mov    DWORD PTR [r10+rax*8+0x8],r8d
   140d1d071:	45 89 4c c2 0c                                  	mov    DWORD PTR [r10+rax*8+0xc],r9d
   140d1d076:	41 ff 82 00 7d 00 00                            	inc    DWORD PTR [r10+0x7d00]
   140d1d07d:	85 c9                                           	test   ecx,ecx
   140d1d07f:	7e 3b                                           	jle    0x140d1d0bc
   140d1d081:	8b d1                                           	mov    edx,ecx
   140d1d083:	44 8b c1                                        	mov    r8d,ecx
   140d1d086:	48 d1 ea                                        	shr    rdx,1
   140d1d089:	4d 03 c0                                        	add    r8,r8
   140d1d08c:	48 03 d2                                        	add    rdx,rdx
   140d1d08f:	8b c1                                           	mov    eax,ecx
   140d1d091:	43 8b 4c c2 0c                                  	mov    ecx,DWORD PTR [r10+r8*8+0xc]
   140d1d096:	41 39 4c d2 0c                                  	cmp    DWORD PTR [r10+rdx*8+0xc],ecx
   140d1d09b:	7d 1f                                           	jge    0x140d1d0bc
   140d1d09d:	43 0f 10 04 c2                                  	movups xmm0,XMMWORD PTR [r10+r8*8]
   140d1d0a2:	d1 e8                                           	shr    eax,1
   140d1d0a4:	8b c8                                           	mov    ecx,eax
   140d1d0a6:	48 03 c0                                        	add    rax,rax
   140d1d0a9:	41 0f 10 0c c2                                  	movups xmm1,XMMWORD PTR [r10+rax*8]
   140d1d0ae:	41 0f 11 04 c2                                  	movups XMMWORD PTR [r10+rax*8],xmm0
   140d1d0b3:	43 0f 11 0c c2                                  	movups XMMWORD PTR [r10+r8*8],xmm1
   140d1d0b8:	85 c9                                           	test   ecx,ecx
   140d1d0ba:	75 c5                                           	jne    0x140d1d081
   140d1d0bc:	c3                                              	ret

; Shared application heap removal  [0x140d1d0c0, 0x140d1d180)
   140d1d0c0:	48 83 ec 08                                     	sub    rsp,0x8
   140d1d0c4:	4c 8b c9                                        	mov    r9,rcx
   140d1d0c7:	33 c0                                           	xor    eax,eax
   140d1d0c9:	48 63 89 00 7d 00 00                            	movsxd rcx,DWORD PTR [rcx+0x7d00]
   140d1d0d0:	85 c9                                           	test   ecx,ecx
   140d1d0d2:	0f 8e a3 00 00 00                               	jle    0x140d1d17b
   140d1d0d8:	44 8d 41 ff                                     	lea    r8d,[rcx-0x1]
   140d1d0dc:	48 8b d1                                        	mov    rdx,rcx
   140d1d0df:	48 03 d2                                        	add    rdx,rdx
   140d1d0e2:	45 89 81 00 7d 00 00                            	mov    DWORD PTR [r9+0x7d00],r8d
   140d1d0e9:	41 0f 10 44 d1 f0                               	movups xmm0,XMMWORD PTR [r9+rdx*8-0x10]
   140d1d0ef:	41 0f 11 01                                     	movups XMMWORD PTR [r9],xmm0
   140d1d0f3:	45 85 c0                                        	test   r8d,r8d
   140d1d0f6:	0f 8e 7f 00 00 00                               	jle    0x140d1d17b
   140d1d0fc:	48 89 1c 24                                     	mov    QWORD PTR [rsp],rbx
   140d1d100:	44 8d 14 00                                     	lea    r10d,[rax+rax*1]
   140d1d104:	48 63 d0                                        	movsxd rdx,eax
   140d1d107:	48 c1 e2 04                                     	shl    rdx,0x4
   140d1d10b:	41 8d 42 01                                     	lea    eax,[r10+0x1]
   140d1d10f:	4d 63 da                                        	movsxd r11,r10d
   140d1d112:	49 03 d1                                        	add    rdx,r9
   140d1d115:	49 c1 e3 04                                     	shl    r11,0x4
   140d1d119:	4d 03 d9                                        	add    r11,r9
   140d1d11c:	41 8b 5b 0c                                     	mov    ebx,DWORD PTR [r11+0xc]
   140d1d120:	3b 5a 0c                                        	cmp    ebx,DWORD PTR [rdx+0xc]
   140d1d123:	7e 25                                           	jle    0x140d1d14a
   140d1d125:	0f 10 02                                        	movups xmm0,XMMWORD PTR [rdx]
   140d1d128:	41 3b c0                                        	cmp    eax,r8d
   140d1d12b:	7d 10                                           	jge    0x140d1d13d
   140d1d12d:	49 63 ca                                        	movsxd rcx,r10d
   140d1d130:	48 ff c1                                        	inc    rcx
   140d1d133:	48 03 c9                                        	add    rcx,rcx
   140d1d136:	41 39 5c c9 0c                                  	cmp    DWORD PTR [r9+rcx*8+0xc],ebx
   140d1d13b:	7f 1e                                           	jg     0x140d1d15b
   140d1d13d:	41 0f 10 0b                                     	movups xmm1,XMMWORD PTR [r11]
   140d1d141:	41 8b c2                                        	mov    eax,r10d
   140d1d144:	41 0f 11 03                                     	movups XMMWORD PTR [r11],xmm0
   140d1d148:	eb 1b                                           	jmp    0x140d1d165
   140d1d14a:	41 3b c0                                        	cmp    eax,r8d
   140d1d14d:	7d 28                                           	jge    0x140d1d177
   140d1d14f:	0f 10 02                                        	movups xmm0,XMMWORD PTR [rdx]
   140d1d152:	49 63 ca                                        	movsxd rcx,r10d
   140d1d155:	48 ff c1                                        	inc    rcx
   140d1d158:	48 03 c9                                        	add    rcx,rcx
   140d1d15b:	41 0f 10 0c c9                                  	movups xmm1,XMMWORD PTR [r9+rcx*8]
   140d1d160:	41 0f 11 04 c9                                  	movups XMMWORD PTR [r9+rcx*8],xmm0
   140d1d165:	0f 11 0a                                        	movups XMMWORD PTR [rdx],xmm1
   140d1d168:	45 8b 81 00 7d 00 00                            	mov    r8d,DWORD PTR [r9+0x7d00]
   140d1d16f:	8d 0c 00                                        	lea    ecx,[rax+rax*1]
   140d1d172:	41 3b c8                                        	cmp    ecx,r8d
   140d1d175:	7c 89                                           	jl     0x140d1d100
   140d1d177:	48 8b 1c 24                                     	mov    rbx,QWORD PTR [rsp]
   140d1d17b:	48 83 c4 08                                     	add    rsp,0x8
   140d1d17f:	c3                                              	ret

; GatherPlants assignment and GatherPlant destination  [0x140d2d607, 0x140d2d89a)
   140d2d607:	41 0f bf 7c 24 1c                               	movsx  edi,WORD PTR [r12+0x1c]
   140d2d60d:	41 0f bf 74 24 1e                               	movsx  esi,WORD PTR [r12+0x1e]
   140d2d613:	45 0f bf 74 24 20                               	movsx  r14d,WORD PTR [r12+0x20]
   140d2d619:	c6 85 10 01 00 00 00                            	mov    BYTE PTR [rbp+0x110],0x0
   140d2d620:	c6 85 85 02 00 00 00                            	mov    BYTE PTR [rbp+0x285],0x0
   140d2d627:	c7 44 24 28 00 00 00 00                         	mov    DWORD PTR [rsp+0x28],0x0
   140d2d62f:	c6 44 24 20 00                                  	mov    BYTE PTR [rsp+0x20],0x0
   140d2d634:	45 0f b7 ce                                     	movzx  r9d,r14w
   140d2d638:	44 0f b7 c6                                     	movzx  r8d,si
   140d2d63c:	0f b7 d7                                        	movzx  edx,di
   140d2d63f:	49 8b cf                                        	mov    rcx,r15
   140d2d642:	e8 e9 df 79 00                                  	call   0x1414cb630
   140d2d647:	84 c0                                           	test   al,al
   140d2d649:	0f 84 ac 00 00 00                               	je     0x140d2d6fb
   140d2d64f:	c6 85 10 01 00 00 01                            	mov    BYTE PTR [rbp+0x110],0x1
   140d2d656:	45 0f b7 ce                                     	movzx  r9d,r14w
   140d2d65a:	44 0f b7 c6                                     	movzx  r8d,si
   140d2d65e:	0f b7 d7                                        	movzx  edx,di
   140d2d661:	49 8b cf                                        	mov    rcx,r15
   140d2d664:	e8 d7 f0 3d ff                                  	call   0x14010c740
   140d2d669:	8b d8                                           	mov    ebx,eax
   140d2d66b:	48 0f be 95 85 02 00 00                         	movsx  rdx,BYTE PTR [rbp+0x285]
   140d2d673:	48 8d 8d 14 01 00 00                            	lea    rcx,[rbp+0x114]
   140d2d67a:	e8 01 fd 40 ff                                  	call   0x14013d380
   140d2d67f:	33 d2                                           	xor    edx,edx
   140d2d681:	48 8b c8                                        	mov    rcx,rax
   140d2d684:	e8 87 31 34 ff                                  	call   0x140070810
   140d2d689:	89 18                                           	mov    DWORD PTR [rax],ebx
   140d2d68b:	48 0f be 95 85 02 00 00                         	movsx  rdx,BYTE PTR [rbp+0x285]
   140d2d693:	48 8d 8d 14 01 00 00                            	lea    rcx,[rbp+0x114]
   140d2d69a:	e8 e1 fc 40 ff                                  	call   0x14013d380
   140d2d69f:	ba 01 00 00 00                                  	mov    edx,0x1
   140d2d6a4:	48 8b c8                                        	mov    rcx,rax
   140d2d6a7:	e8 64 31 34 ff                                  	call   0x140070810
   140d2d6ac:	89 38                                           	mov    DWORD PTR [rax],edi
   140d2d6ae:	48 0f be 95 85 02 00 00                         	movsx  rdx,BYTE PTR [rbp+0x285]
   140d2d6b6:	48 8d 8d 14 01 00 00                            	lea    rcx,[rbp+0x114]
   140d2d6bd:	e8 be fc 40 ff                                  	call   0x14013d380
   140d2d6c2:	ba 02 00 00 00                                  	mov    edx,0x2
   140d2d6c7:	48 8b c8                                        	mov    rcx,rax
   140d2d6ca:	e8 41 31 34 ff                                  	call   0x140070810
   140d2d6cf:	89 30                                           	mov    DWORD PTR [rax],esi
   140d2d6d1:	48 0f be 95 85 02 00 00                         	movsx  rdx,BYTE PTR [rbp+0x285]
   140d2d6d9:	48 8d 8d 14 01 00 00                            	lea    rcx,[rbp+0x114]
   140d2d6e0:	e8 9b fc 40 ff                                  	call   0x14013d380
   140d2d6e5:	ba 03 00 00 00                                  	mov    edx,0x3
   140d2d6ea:	48 8b c8                                        	mov    rcx,rax
   140d2d6ed:	e8 1e 31 34 ff                                  	call   0x140070810
   140d2d6f2:	44 89 30                                        	mov    DWORD PTR [rax],r14d
   140d2d6f5:	fe 85 85 02 00 00                               	inc    BYTE PTR [rbp+0x285]
   140d2d6fb:	49 8b 4d 00                                     	mov    rcx,QWORD PTR [r13+0x0]
   140d2d6ff:	e8 8c fd d2 ff                                  	call   0x140a5d490
   140d2d704:	48 c7 44 24 20 00 00 00 00                      	mov    QWORD PTR [rsp+0x20],0x0
   140d2d70d:	41 b1 01                                        	mov    r9b,0x1
   140d2d710:	45 33 c0                                        	xor    r8d,r8d
   140d2d713:	33 d2                                           	xor    edx,edx
   140d2d715:	49 8b 4d 00                                     	mov    rcx,QWORD PTR [r13+0x0]
   140d2d719:	e8 82 3e 61 00                                  	call   0x1413415a0
   140d2d71e:	49 8b d4                                        	mov    rdx,r12
   140d2d721:	49 8b 4d 00                                     	mov    rcx,QWORD PTR [r13+0x0]
   140d2d725:	e8 46 72 61 00                                  	call   0x141344970
   140d2d72a:	49 8b 45 00                                     	mov    rax,QWORD PTR [r13+0x0]
   140d2d72e:	81 88 10 01 00 00 00 10 00 00                   	or     DWORD PTR [rax+0x110],0x1000
   140d2d738:	49 8b 4d 00                                     	mov    rcx,QWORD PTR [r13+0x0]
   140d2d73c:	e8 df 78 34 ff                                  	call   0x140075020
   140d2d741:	48 c7 c6 ff ff ff ff                            	mov    rsi,0xffffffffffffffff
   140d2d748:	32 c0                                           	xor    al,al
   140d2d74a:	88 85 84 02 00 00                               	mov    BYTE PTR [rbp+0x284],al
   140d2d750:	38 85 85 02 00 00                               	cmp    BYTE PTR [rbp+0x285],al
   140d2d756:	0f 8e 1a 01 00 00                               	jle    0x140d2d876
   140d2d75c:	0f 1f 40 00                                     	nop    DWORD PTR [rax+0x0]
   140d2d760:	48 0f be d0                                     	movsx  rdx,al
   140d2d764:	48 8d 8d 14 01 00 00                            	lea    rcx,[rbp+0x114]
   140d2d76b:	e8 10 fc 40 ff                                  	call   0x14013d380
   140d2d770:	48 8b f8                                        	mov    rdi,rax
   140d2d773:	49 8b 55 00                                     	mov    rdx,QWORD PTR [r13+0x0]
   140d2d777:	44 0f b7 8a ac 00 00 00                         	movzx  r9d,WORD PTR [rdx+0xac]
   140d2d77f:	44 0f b7 82 aa 00 00 00                         	movzx  r8d,WORD PTR [rdx+0xaa]
   140d2d787:	0f b7 92 a8 00 00 00                            	movzx  edx,WORD PTR [rdx+0xa8]
   140d2d78e:	49 8b cf                                        	mov    rcx,r15
   140d2d791:	e8 aa ef 3d ff                                  	call   0x14010c740
   140d2d796:	8b d8                                           	mov    ebx,eax
   140d2d798:	33 d2                                           	xor    edx,edx
   140d2d79a:	48 8b cf                                        	mov    rcx,rdi
   140d2d79d:	e8 6e 30 34 ff                                  	call   0x140070810
   140d2d7a2:	39 18                                           	cmp    DWORD PTR [rax],ebx
   140d2d7a4:	0f 85 b1 00 00 00                               	jne    0x140d2d85b
   140d2d7aa:	48 0f be 95 84 02 00 00                         	movsx  rdx,BYTE PTR [rbp+0x284]
   140d2d7b2:	48 8d 8d 14 01 00 00                            	lea    rcx,[rbp+0x114]
   140d2d7b9:	e8 c2 fb 40 ff                                  	call   0x14013d380
   140d2d7be:	ba 01 00 00 00                                  	mov    edx,0x1
   140d2d7c3:	48 8b c8                                        	mov    rcx,rax
   140d2d7c6:	e8 45 30 34 ff                                  	call   0x140070810
   140d2d7cb:	0f b7 18                                        	movzx  ebx,WORD PTR [rax]
   140d2d7ce:	48 0f be 95 84 02 00 00                         	movsx  rdx,BYTE PTR [rbp+0x284]
   140d2d7d6:	48 8d 8d 14 01 00 00                            	lea    rcx,[rbp+0x114]
   140d2d7dd:	e8 9e fb 40 ff                                  	call   0x14013d380
   140d2d7e2:	ba 02 00 00 00                                  	mov    edx,0x2
   140d2d7e7:	48 8b c8                                        	mov    rcx,rax
   140d2d7ea:	e8 21 30 34 ff                                  	call   0x140070810
   140d2d7ef:	0f b7 38                                        	movzx  edi,WORD PTR [rax]
   140d2d7f2:	48 0f be 95 84 02 00 00                         	movsx  rdx,BYTE PTR [rbp+0x284]
   140d2d7fa:	48 8d 8d 14 01 00 00                            	lea    rcx,[rbp+0x114]
   140d2d801:	e8 7a fb 40 ff                                  	call   0x14013d380
   140d2d806:	ba 03 00 00 00                                  	mov    edx,0x3
   140d2d80b:	48 8b c8                                        	mov    rcx,rax
   140d2d80e:	e8 fd 2f 34 ff                                  	call   0x140070810
   140d2d813:	44 0f b7 30                                     	movzx  r14d,WORD PTR [rax]
   140d2d817:	49 8b 45 00                                     	mov    rax,QWORD PTR [r13+0x0]
   140d2d81b:	45 0f b7 c6                                     	movzx  r8d,r14w
   140d2d81f:	66 44 2b 80 ac 00 00 00                         	sub    r8w,WORD PTR [rax+0xac]
   140d2d827:	0f b7 d7                                        	movzx  edx,di
   140d2d82a:	66 2b 90 aa 00 00 00                            	sub    dx,WORD PTR [rax+0xaa]
   140d2d831:	0f b7 cb                                        	movzx  ecx,bx
   140d2d834:	66 2b 88 a8 00 00 00                            	sub    cx,WORD PTR [rax+0xa8]
   140d2d83b:	e8 00 43 cd ff                                  	call   0x140a01b40
   140d2d840:	66 3b c6                                        	cmp    ax,si
   140d2d843:	7c 06                                           	jl     0x140d2d84b
   140d2d845:	66 83 fe ff                                     	cmp    si,0xffff
   140d2d849:	75 10                                           	jne    0x140d2d85b
   140d2d84b:	0f b7 f0                                        	movzx  esi,ax
   140d2d84e:	66 89 5d 04                                     	mov    WORD PTR [rbp+0x4],bx
   140d2d852:	66 89 7d 08                                     	mov    WORD PTR [rbp+0x8],di
   140d2d856:	66 44 89 75 0c                                  	mov    WORD PTR [rbp+0xc],r14w
   140d2d85b:	0f b6 85 84 02 00 00                            	movzx  eax,BYTE PTR [rbp+0x284]
   140d2d862:	fe c0                                           	inc    al
   140d2d864:	88 85 84 02 00 00                               	mov    BYTE PTR [rbp+0x284],al
   140d2d86a:	3a 85 85 02 00 00                               	cmp    al,BYTE PTR [rbp+0x285]
   140d2d870:	0f 8c ea fe ff ff                               	jl     0x140d2d760
   140d2d876:	c7 44 24 20 93 00 00 00                         	mov    DWORD PTR [rsp+0x20],0x93
   140d2d87e:	44 0f b7 4d 0c                                  	movzx  r9d,WORD PTR [rbp+0xc]
   140d2d883:	44 0f b7 45 08                                  	movzx  r8d,WORD PTR [rbp+0x8]
   140d2d888:	0f b7 55 04                                     	movzx  edx,WORD PTR [rbp+0x4]
   140d2d88c:	49 8b 4d 00                                     	mov    rcx,QWORD PTR [r13+0x0]
   140d2d890:	e8 9b 75 34 ff                                  	call   0x140074e30
   140d2d895:	e9 34 2d 00 00                                  	jmp    0x140d305ce

; Worker reference and current_job write  [0x141344e83, 0x141344e9e)
   141344e83:	44 8b 86 30 01 00 00                            	mov    r8d,DWORD PTR [rsi+0x130]
   141344e8a:	ba 13 00 00 00                                  	mov    edx,0x13
   141344e8f:	48 8b cf                                        	mov    rcx,rdi
   141344e92:	e8 59 fa 9d ff                                  	call   0x140d248f0
   141344e97:	48 89 be d8 04 00 00                            	mov    QWORD PTR [rsi+0x4d8],rdi

; Invalidate posting, clear job and advance heap  [0x140d305d4, 0x140d30606)
   140d305d4:	48 8b 85 98 00 00 00                            	mov    rax,QWORD PTR [rbp+0x98]
   140d305db:	83 48 10 01                                     	or     DWORD PTR [rax+0x10],0x1
   140d305df:	48 c7 40 08 00 00 00 00                         	mov    QWORD PTR [rax+0x8],0x0
   140d305e7:	33 d2                                           	xor    edx,edx
   140d305e9:	49 8b cd                                        	mov    rcx,r13
   140d305ec:	e8 cf ca fe ff                                  	call   0x140d1d0c0
   140d305f1:	41 83 bf f8 c9 01 00 00                         	cmp    DWORD PTR [r15+0x1c9f8],0x0
   140d305f9:	48 8b 8d 90 00 00 00                            	mov    rcx,QWORD PTR [rbp+0x90]
   140d30600:	0f 8f 6b 8a ff ff                               	jg     0x140d29071
