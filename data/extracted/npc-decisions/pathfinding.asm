; Connectivity lookup with conditional reindex  [0x14010c740, 0x14010c7f9)
   14010c740:	48 89 5c 24 08                                  	mov    QWORD PTR [rsp+0x8],rbx
   14010c745:	48 89 6c 24 10                                  	mov    QWORD PTR [rsp+0x10],rbp
   14010c74a:	48 89 74 24 18                                  	mov    QWORD PTR [rsp+0x18],rsi
   14010c74f:	57                                              	push   rdi
   14010c750:	48 83 ec 20                                     	sub    rsp,0x20
   14010c754:	80 b9 0c 4c 13 00 00                            	cmp    BYTE PTR [rcx+0x134c0c],0x0
   14010c75b:	48 8b d9                                        	mov    rbx,rcx
   14010c75e:	49 0f bf e9                                     	movsx  rbp,r9w
   14010c762:	49 0f bf f0                                     	movsx  rsi,r8w
   14010c766:	48 0f bf fa                                     	movsx  rdi,dx
   14010c76a:	74 05                                           	je     0x14010c771
   14010c76c:	e8 df d4 f4 00                                  	call   0x141059c50
   14010c771:	66 85 ff                                        	test   di,di
   14010c774:	78 6c                                           	js     0x14010c7e2
   14010c776:	44 8b c7                                        	mov    r8d,edi
   14010c779:	3b bb ec 6b 11 00                               	cmp    edi,DWORD PTR [rbx+0x116bec]
   14010c77f:	7d 61                                           	jge    0x14010c7e2
   14010c781:	66 85 f6                                        	test   si,si
   14010c784:	78 5c                                           	js     0x14010c7e2
   14010c786:	44 8b ce                                        	mov    r9d,esi
   14010c789:	3b b3 f0 6b 11 00                               	cmp    esi,DWORD PTR [rbx+0x116bf0]
   14010c78f:	7d 51                                           	jge    0x14010c7e2
   14010c791:	66 85 ed                                        	test   bp,bp
   14010c794:	78 4c                                           	js     0x14010c7e2
   14010c796:	3b ab f4 6b 11 00                               	cmp    ebp,DWORD PTR [rbx+0x116bf4]
   14010c79c:	7d 44                                           	jge    0x14010c7e2
   14010c79e:	48 8b 8b b8 6b 11 00                            	mov    rcx,QWORD PTR [rbx+0x116bb8]
   14010c7a5:	48 85 c9                                        	test   rcx,rcx
   14010c7a8:	74 38                                           	je     0x14010c7e2
   14010c7aa:	48 8b c7                                        	mov    rax,rdi
   14010c7ad:	48 8b d6                                        	mov    rdx,rsi
   14010c7b0:	48 c1 e8 04                                     	shr    rax,0x4
   14010c7b4:	48 c1 ea 04                                     	shr    rdx,0x4
   14010c7b8:	48 8b 04 c1                                     	mov    rax,QWORD PTR [rcx+rax*8]
   14010c7bc:	48 8b 04 d0                                     	mov    rax,QWORD PTR [rax+rdx*8]
   14010c7c0:	48 8b 04 e8                                     	mov    rax,QWORD PTR [rax+rbp*8]
   14010c7c4:	48 85 c0                                        	test   rax,rax
   14010c7c7:	74 19                                           	je     0x14010c7e2
   14010c7c9:	41 83 e0 0f                                     	and    r8d,0xf
   14010c7cd:	41 83 e1 0f                                     	and    r9d,0xf
   14010c7d1:	49 c1 e0 04                                     	shl    r8,0x4
   14010c7d5:	4d 03 c1                                        	add    r8,r9
   14010c7d8:	42 8b 84 80 a0 11 00 00                         	mov    eax,DWORD PTR [rax+r8*4+0x11a0]
   14010c7e0:	eb 02                                           	jmp    0x14010c7e4
   14010c7e2:	33 c0                                           	xor    eax,eax
   14010c7e4:	48 8b 5c 24 30                                  	mov    rbx,QWORD PTR [rsp+0x30]
   14010c7e9:	48 8b 6c 24 38                                  	mov    rbp,QWORD PTR [rsp+0x38]
   14010c7ee:	48 8b 74 24 40                                  	mov    rsi,QWORD PTR [rsp+0x40]
   14010c7f3:	48 83 c4 20                                     	add    rsp,0x20
   14010c7f7:	5f                                              	pop    rdi
   14010c7f8:	c3                                              	ret

; Reindex flag, next_levelmap and pathstart  [0x141059c50, 0x141059cc5)
   141059c50:	48 89 4c 24 08                                  	mov    QWORD PTR [rsp+0x8],rcx
   141059c55:	53                                              	push   rbx
   141059c56:	55                                              	push   rbp
   141059c57:	56                                              	push   rsi
   141059c58:	57                                              	push   rdi
   141059c59:	41 54                                           	push   r12
   141059c5b:	41 55                                           	push   r13
   141059c5d:	41 56                                           	push   r14
   141059c5f:	41 57                                           	push   r15
   141059c61:	48 81 ec d8 00 00 00                            	sub    rsp,0xd8
   141059c68:	8b 81 4c d4 26 00                               	mov    eax,DWORD PTR [rcx+0x26d44c]
   141059c6e:	41 b8 01 00 00 00                               	mov    r8d,0x1
   141059c74:	44 89 81 58 d4 26 00                            	mov    DWORD PTR [rcx+0x26d458],r8d
   141059c7b:	4c 8b d9                                        	mov    r11,rcx
   141059c7e:	c6 81 0c 4c 13 00 00                            	mov    BYTE PTR [rcx+0x134c0c],0x0
   141059c85:	3d 00 94 35 77                                  	cmp    eax,0x77359400
   141059c8a:	7c 07                                           	jl     0x141059c93
   141059c8c:	44 88 81 50 d4 26 00                            	mov    BYTE PTR [rcx+0x26d450],r8b
   141059c93:	80 b9 50 d4 26 00 00                            	cmp    BYTE PTR [rcx+0x26d450],0x0
   141059c9a:	74 17                                           	je     0x141059cb3
   141059c9c:	e8 8f 0b 40 00                                  	call   0x14145a830
   141059ca1:	ba 05 00 00 00                                  	mov    edx,0x5
   141059ca6:	41 c6 83 50 d4 26 00 00                         	mov    BYTE PTR [r11+0x26d450],0x0
   141059cae:	49 8b cb                                        	mov    rcx,r11
   141059cb1:	eb 06                                           	jmp    0x141059cb9
   141059cb3:	8d 90 e0 93 04 00                               	lea    edx,[rax+0x493e0]
   141059cb9:	b8 4c d4 26 00                                  	mov    eax,0x26d44c
   141059cbe:	89 54 24 74                                     	mov    DWORD PTR [rsp+0x74],edx
   141059cc2:	89 14 01                                        	mov    DWORD PTR [rcx+rax*1],edx

; Destination and path resets for a unit and its mount  [0x140074e30, 0x140075019)
   140074e30:	48 89 6c 24 10                                  	mov    QWORD PTR [rsp+0x10],rbp
   140074e35:	48 89 74 24 18                                  	mov    QWORD PTR [rsp+0x18],rsi
   140074e3a:	48 89 7c 24 20                                  	mov    QWORD PTR [rsp+0x20],rdi
   140074e3f:	41 56                                           	push   r14
   140074e41:	0f bf 81 c6 00 00 00                            	movsx  eax,WORD PTR [rcx+0xc6]
   140074e48:	41 0f b7 f0                                     	movzx  esi,r8w
   140074e4c:	44 8b 74 24 30                                  	mov    r14d,DWORD PTR [rsp+0x30]
   140074e51:	0f b7 ea                                        	movzx  ebp,dx
   140074e54:	41 3b c6                                        	cmp    eax,r14d
   140074e57:	75 21                                           	jne    0x140074e7a
   140074e59:	66 39 91 c0 00 00 00                            	cmp    WORD PTR [rcx+0xc0],dx
   140074e60:	75 18                                           	jne    0x140074e7a
   140074e62:	66 44 39 81 c2 00 00 00                         	cmp    WORD PTR [rcx+0xc2],r8w
   140074e6a:	75 0e                                           	jne    0x140074e7a
   140074e6c:	66 44 39 89 c4 00 00 00                         	cmp    WORD PTR [rcx+0xc4],r9w
   140074e74:	0f 84 8d 01 00 00                               	je     0x140075007
   140074e7a:	66 89 a9 c0 00 00 00                            	mov    WORD PTR [rcx+0xc0],bp
   140074e81:	66 89 b1 c2 00 00 00                            	mov    WORD PTR [rcx+0xc2],si
   140074e88:	66 44 89 89 c4 00 00 00                         	mov    WORD PTR [rcx+0xc4],r9w
   140074e90:	66 44 89 b1 c6 00 00 00                         	mov    WORD PTR [rcx+0xc6],r14w
   140074e98:	48 8b 81 c8 00 00 00                            	mov    rax,QWORD PTR [rcx+0xc8]
   140074e9f:	48 3b 81 d0 00 00 00                            	cmp    rax,QWORD PTR [rcx+0xd0]
   140074ea6:	74 07                                           	je     0x140074eaf
   140074ea8:	48 89 81 d0 00 00 00                            	mov    QWORD PTR [rcx+0xd0],rax
   140074eaf:	48 8b 81 e0 00 00 00                            	mov    rax,QWORD PTR [rcx+0xe0]
   140074eb6:	48 3b 81 e8 00 00 00                            	cmp    rax,QWORD PTR [rcx+0xe8]
   140074ebd:	74 07                                           	je     0x140074ec6
   140074ebf:	48 89 81 e8 00 00 00                            	mov    QWORD PTR [rcx+0xe8],rax
   140074ec6:	48 8b 81 f8 00 00 00                            	mov    rax,QWORD PTR [rcx+0xf8]
   140074ecd:	48 3b 81 00 01 00 00                            	cmp    rax,QWORD PTR [rcx+0x100]
   140074ed4:	74 07                                           	je     0x140074edd
   140074ed6:	48 89 81 00 01 00 00                            	mov    QWORD PTR [rcx+0x100],rax
   140074edd:	f7 81 10 01 00 00 00 02 00 00                   	test   DWORD PTR [rcx+0x110],0x200
   140074ee7:	0f 84 1a 01 00 00                               	je     0x140075007
   140074eed:	66 83 b9 e0 03 00 00 00                         	cmp    WORD PTR [rcx+0x3e0],0x0
   140074ef5:	0f 85 0c 01 00 00                               	jne    0x140075007
   140074efb:	4c 8b 15 16 90 39 02                            	mov    r10,QWORD PTR [rip+0x2399016]        # 0x14240df18
   140074f02:	44 8b 99 dc 03 00 00                            	mov    r11d,DWORD PTR [rcx+0x3dc]
   140074f09:	48 89 5c 24 10                                  	mov    QWORD PTR [rsp+0x10],rbx
   140074f0e:	48 8b 1d fb 8f 39 02                            	mov    rbx,QWORD PTR [rip+0x2398ffb]        # 0x14240df10  ; world.units.all
   140074f15:	4c 2b d3                                        	sub    r10,rbx
   140074f18:	49 c1 fa 03                                     	sar    r10,0x3
   140074f1c:	45 85 d2                                        	test   r10d,r10d
   140074f1f:	0f 84 dd 00 00 00                               	je     0x140075002
   140074f25:	41 83 fb ff                                     	cmp    r11d,0xffffffff
   140074f29:	0f 84 d3 00 00 00                               	je     0x140075002
   140074f2f:	45 33 c0                                        	xor    r8d,r8d
   140074f32:	41 83 ea 01                                     	sub    r10d,0x1
   140074f36:	78 34                                           	js     0x140074f6c
   140074f38:	0f 1f 84 00 00 00 00 00                         	nop    DWORD PTR [rax+rax*1+0x0]
   140074f40:	43 8d 14 10                                     	lea    edx,[r8+r10*1]
   140074f44:	d1 fa                                           	sar    edx,1
   140074f46:	48 63 c2                                        	movsxd rax,edx
   140074f49:	48 8b 04 c3                                     	mov    rax,QWORD PTR [rbx+rax*8]
   140074f4d:	44 39 98 30 01 00 00                            	cmp    DWORD PTR [rax+0x130],r11d
   140074f54:	74 18                                           	je     0x140074f6e
   140074f56:	8d 42 01                                        	lea    eax,[rdx+0x1]
   140074f59:	44 0f 4e c0                                     	cmovle r8d,eax
   140074f5d:	8d 42 ff                                        	lea    eax,[rdx-0x1]
   140074f60:	41 0f 4e c2                                     	cmovle eax,r10d
   140074f64:	44 8b d0                                        	mov    r10d,eax
   140074f67:	44 3b c0                                        	cmp    r8d,eax
   140074f6a:	7e d4                                           	jle    0x140074f40
   140074f6c:	33 c0                                           	xor    eax,eax
   140074f6e:	48 85 c0                                        	test   rax,rax
   140074f71:	0f 84 8b 00 00 00                               	je     0x140075002
   140074f77:	0f bf 89 c6 00 00 00                            	movsx  ecx,WORD PTR [rcx+0xc6]
   140074f7e:	41 3b ce                                        	cmp    ecx,r14d
   140074f81:	75 1c                                           	jne    0x140074f9f
   140074f83:	66 39 a8 c0 00 00 00                            	cmp    WORD PTR [rax+0xc0],bp
   140074f8a:	75 13                                           	jne    0x140074f9f
   140074f8c:	66 39 b0 c2 00 00 00                            	cmp    WORD PTR [rax+0xc2],si
   140074f93:	75 0a                                           	jne    0x140074f9f
   140074f95:	66 44 39 88 c4 00 00 00                         	cmp    WORD PTR [rax+0xc4],r9w
   140074f9d:	74 63                                           	je     0x140075002
   140074f9f:	66 89 a8 c0 00 00 00                            	mov    WORD PTR [rax+0xc0],bp
   140074fa6:	66 89 b0 c2 00 00 00                            	mov    WORD PTR [rax+0xc2],si
   140074fad:	66 44 89 88 c4 00 00 00                         	mov    WORD PTR [rax+0xc4],r9w
   140074fb5:	66 44 89 b0 c6 00 00 00                         	mov    WORD PTR [rax+0xc6],r14w
   140074fbd:	48 8b 88 c8 00 00 00                            	mov    rcx,QWORD PTR [rax+0xc8]
   140074fc4:	48 3b 88 d0 00 00 00                            	cmp    rcx,QWORD PTR [rax+0xd0]
   140074fcb:	74 07                                           	je     0x140074fd4
   140074fcd:	48 89 88 d0 00 00 00                            	mov    QWORD PTR [rax+0xd0],rcx
   140074fd4:	48 8b 88 e0 00 00 00                            	mov    rcx,QWORD PTR [rax+0xe0]
   140074fdb:	48 3b 88 e8 00 00 00                            	cmp    rcx,QWORD PTR [rax+0xe8]
   140074fe2:	74 07                                           	je     0x140074feb
   140074fe4:	48 89 88 e8 00 00 00                            	mov    QWORD PTR [rax+0xe8],rcx
   140074feb:	48 8b 88 f8 00 00 00                            	mov    rcx,QWORD PTR [rax+0xf8]
   140074ff2:	48 3b 88 00 01 00 00                            	cmp    rcx,QWORD PTR [rax+0x100]
   140074ff9:	74 07                                           	je     0x140075002
   140074ffb:	48 89 88 00 01 00 00                            	mov    QWORD PTR [rax+0x100],rcx
   140075002:	48 8b 5c 24 10                                  	mov    rbx,QWORD PTR [rsp+0x10]
   140075007:	48 8b 6c 24 18                                  	mov    rbp,QWORD PTR [rsp+0x18]
   14007500c:	48 8b 74 24 20                                  	mov    rsi,QWORD PTR [rsp+0x20]
   140075011:	48 8b 7c 24 28                                  	mov    rdi,QWORD PTR [rsp+0x28]
   140075016:	41 5e                                           	pop    r14
   140075018:	c3                                              	ret

; Route query on world  [0x1413d59c3, 0x1413d5a01)
   1413d59c3:	41 0f b7 87 c2 00 00 00                         	movzx  eax,WORD PTR [r15+0xc2]
   1413d59cb:	66 89 44 24 28                                  	mov    WORD PTR [rsp+0x28],ax
   1413d59d0:	41 0f b7 87 c0 00 00 00                         	movzx  eax,WORD PTR [r15+0xc0]
   1413d59d8:	66 89 44 24 20                                  	mov    WORD PTR [rsp+0x20],ax
   1413d59dd:	45 0f b7 8f ac 00 00 00                         	movzx  r9d,WORD PTR [r15+0xac]
   1413d59e5:	45 0f b7 87 aa 00 00 00                         	movzx  r8d,WORD PTR [r15+0xaa]
   1413d59ed:	41 0f b7 97 a8 00 00 00                         	movzx  edx,WORD PTR [r15+0xa8]
   1413d59f5:	48 8d 0d 54 49 02 01                            	lea    rcx,[rip+0x1024954]        # 0x1423fa350  ; world
   1413d59fc:	e8 ef fd 9e ff                                  	call   0x140dc57f0

; World search markers, origin, destination and distances  [0x140dc59ea, 0x140dc5b12)
   140dc59ea:	41 8b 86 4c d4 26 00                            	mov    eax,DWORD PTR [r14+0x26d44c]
   140dc59f1:	3d 00 94 35 77                                  	cmp    eax,0x77359400
   140dc59f6:	7c 08                                           	jl     0x140dc5a00
   140dc59f8:	41 c6 86 50 d4 26 00 01                         	mov    BYTE PTR [r14+0x26d450],0x1
   140dc5a00:	41 80 be 50 d4 26 00 00                         	cmp    BYTE PTR [r14+0x26d450],0x0
   140dc5a08:	41 ba 01 00 00 00                               	mov    r10d,0x1
   140dc5a0e:	74 15                                           	je     0x140dc5a25
   140dc5a10:	49 8b ce                                        	mov    rcx,r14
   140dc5a13:	e8 18 4e 69 00                                  	call   0x14145a830
   140dc5a18:	41 8b ca                                        	mov    ecx,r10d
   140dc5a1b:	41 c6 86 50 d4 26 00 00                         	mov    BYTE PTR [r14+0x26d450],0x0
   140dc5a23:	eb 06                                           	jmp    0x140dc5a2b
   140dc5a25:	8d 88 a0 25 26 00                               	lea    ecx,[rax+0x2625a0]
   140dc5a2b:	b8 4c d4 26 00                                  	mov    eax,0x26d44c
   140dc5a30:	49 8b d6                                        	mov    rdx,r14
   140dc5a33:	89 0c 02                                        	mov    DWORD PTR [rdx+rax*1],ecx
   140dc5a36:	b9 60 ea 00 00                                  	mov    ecx,0xea60
   140dc5a3b:	41 0f b7 86 52 d4 26 00                         	movzx  eax,WORD PTR [r14+0x26d452]
   140dc5a43:	66 3b c1                                        	cmp    ax,cx
   140dc5a46:	72 07                                           	jb     0x140dc5a4f
   140dc5a48:	45 88 96 54 d4 26 00                            	mov    BYTE PTR [r14+0x26d454],r10b
   140dc5a4f:	41 80 be 54 d4 26 00 00                         	cmp    BYTE PTR [r14+0x26d454],0x0
   140dc5a57:	74 16                                           	je     0x140dc5a6f
   140dc5a59:	49 8b ce                                        	mov    rcx,r14
   140dc5a5c:	e8 2f 4e 69 00                                  	call   0x14145a890
   140dc5a61:	41 0f b7 c2                                     	movzx  eax,r10w
   140dc5a65:	41 c6 86 54 d4 26 00 00                         	mov    BYTE PTR [r14+0x26d454],0x0
   140dc5a6d:	eb 08                                           	jmp    0x140dc5a77
   140dc5a6f:	b9 a0 00 00 00                                  	mov    ecx,0xa0
   140dc5a74:	66 03 c1                                        	add    ax,cx
   140dc5a77:	44 0f bf 4d 77                                  	movsx  r9d,WORD PTR [rbp+0x77]
   140dc5a7c:	4d 8d 9e 44 d4 26 00                            	lea    r11,[r14+0x26d444]
   140dc5a83:	45 33 ed                                        	xor    r13d,r13d
   140dc5a86:	b9 52 d4 26 00                                  	mov    ecx,0x26d452
   140dc5a8b:	49 8b d6                                        	mov    rdx,r14
   140dc5a8e:	44 89 6d db                                     	mov    DWORD PTR [rbp-0x25],r13d
   140dc5a92:	66 89 04 0a                                     	mov    WORD PTR [rdx+rcx*1],ax
   140dc5a96:	8b cf                                           	mov    ecx,edi
   140dc5a98:	0f bf 45 67                                     	movsx  eax,WORD PTR [rbp+0x67]
   140dc5a9c:	2b c8                                           	sub    ecx,eax
   140dc5a9e:	66 45 89 8e 3e d4 26 00                         	mov    WORD PTR [r14+0x26d43e],r9w
   140dc5aa6:	8b d1                                           	mov    edx,ecx
   140dc5aa8:	66 41 89 86 3a d4 26 00                         	mov    WORD PTR [r14+0x26d43a],ax
   140dc5ab0:	f7 da                                           	neg    edx
   140dc5ab2:	0f bf c3                                        	movsx  eax,bx
   140dc5ab5:	45 89 ae 30 d4 26 00                            	mov    DWORD PTR [r14+0x26d430],r13d
   140dc5abc:	0f 48 d1                                        	cmovs  edx,ecx
   140dc5abf:	66 41 89 be 34 d4 26 00                         	mov    WORD PTR [r14+0x26d434],di
   140dc5ac7:	41 8b cc                                        	mov    ecx,r12d
   140dc5aca:	66 45 89 a6 36 d4 26 00                         	mov    WORD PTR [r14+0x26d436],r12w
   140dc5ad2:	2b c8                                           	sub    ecx,eax
   140dc5ad4:	66 45 89 be 38 d4 26 00                         	mov    WORD PTR [r14+0x26d438],r15w
   140dc5adc:	44 8b c1                                        	mov    r8d,ecx
   140dc5adf:	66 41 89 9e 3c d4 26 00                         	mov    WORD PTR [r14+0x26d43c],bx
   140dc5ae7:	41 f7 d8                                        	neg    r8d
   140dc5aea:	41 89 96 40 d4 26 00                            	mov    DWORD PTR [r14+0x26d440],edx
   140dc5af1:	44 0f 48 c1                                     	cmovs  r8d,ecx
   140dc5af5:	41 8b cf                                        	mov    ecx,r15d
   140dc5af8:	41 2b c9                                        	sub    ecx,r9d
   140dc5afb:	45 89 86 44 d4 26 00                            	mov    DWORD PTR [r14+0x26d444],r8d
   140dc5b02:	44 8b d1                                        	mov    r10d,ecx
   140dc5b05:	44 8b ca                                        	mov    r9d,edx
   140dc5b08:	41 f7 da                                        	neg    r10d
   140dc5b0b:	44 0f 48 d1                                     	cmovs  r10d,ecx
   140dc5b0f:	41 3b d0                                        	cmp    edx,r8d
