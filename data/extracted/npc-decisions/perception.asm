; Copy last spotted IDs and clear count  [0x141502758, 0x1415027d8)
   141502758:	4c 63 b6 e4 11 00 00                            	movsxd r14,DWORD PTR [rsi+0x11e4]
   14150275f:	48 8d 86 c4 0e 00 00                            	lea    rax,[rsi+0xec4]
   141502766:	48 8d 8d 30 0d 00 00                            	lea    rcx,[rbp+0xd30]
   14150276d:	ba 06 00 00 00                                  	mov    edx,0x6
   141502772:	0f 10 00                                        	movups xmm0,XMMWORD PTR [rax]
   141502775:	0f 11 01                                        	movups XMMWORD PTR [rcx],xmm0
   141502778:	0f 10 48 10                                     	movups xmm1,XMMWORD PTR [rax+0x10]
   14150277c:	0f 11 49 10                                     	movups XMMWORD PTR [rcx+0x10],xmm1
   141502780:	0f 10 40 20                                     	movups xmm0,XMMWORD PTR [rax+0x20]
   141502784:	0f 11 41 20                                     	movups XMMWORD PTR [rcx+0x20],xmm0
   141502788:	0f 10 48 30                                     	movups xmm1,XMMWORD PTR [rax+0x30]
   14150278c:	0f 11 49 30                                     	movups XMMWORD PTR [rcx+0x30],xmm1
   141502790:	0f 10 40 40                                     	movups xmm0,XMMWORD PTR [rax+0x40]
   141502794:	0f 11 41 40                                     	movups XMMWORD PTR [rcx+0x40],xmm0
   141502798:	0f 10 48 50                                     	movups xmm1,XMMWORD PTR [rax+0x50]
   14150279c:	0f 11 49 50                                     	movups XMMWORD PTR [rcx+0x50],xmm1
   1415027a0:	0f 10 40 60                                     	movups xmm0,XMMWORD PTR [rax+0x60]
   1415027a4:	0f 11 41 60                                     	movups XMMWORD PTR [rcx+0x60],xmm0
   1415027a8:	48 8d 89 80 00 00 00                            	lea    rcx,[rcx+0x80]
   1415027af:	0f 10 48 70                                     	movups xmm1,XMMWORD PTR [rax+0x70]
   1415027b3:	0f 11 49 f0                                     	movups XMMWORD PTR [rcx-0x10],xmm1
   1415027b7:	48 8d 80 80 00 00 00                            	lea    rax,[rax+0x80]
   1415027be:	49 2b d3                                        	sub    rdx,r11
   1415027c1:	75 af                                           	jne    0x141502772
   1415027c3:	0f 10 00                                        	movups xmm0,XMMWORD PTR [rax]
   1415027c6:	0f 11 01                                        	movups XMMWORD PTR [rcx],xmm0
   1415027c9:	0f 10 48 10                                     	movups xmm1,XMMWORD PTR [rax+0x10]
   1415027cd:	0f 11 49 10                                     	movups XMMWORD PTR [rcx+0x10],xmm1
   1415027d1:	44 89 a6 e4 11 00 00                            	mov    DWORD PTR [rsi+0x11e4],r12d

; Iterate context blocks, exclude self, compare unit references  [0x141502b1c, 0x141502c7a)
   141502b1c:	4c 8b 25 6d b4 f0 00                            	mov    r12,QWORD PTR [rip+0xf0b46d]        # 0x14240df90  ; unit context blocks begin
   141502b23:	4c 8b 2d 6e b4 f0 00                            	mov    r13,QWORD PTR [rip+0xf0b46e]        # 0x14240df98  ; unit context blocks end
   141502b2a:	4c 89 6d e0                                     	mov    QWORD PTR [rbp-0x20],r13
   141502b2e:	4c 89 75 40                                     	mov    QWORD PTR [rbp+0x40],r14
   141502b32:	4c 89 65 08                                     	mov    QWORD PTR [rbp+0x8],r12
   141502b36:	4d 3b e5                                        	cmp    r12,r13
   141502b39:	0f 83 2a 0d 00 00                               	jae    0x141503869
   141502b3f:	49 8b 14 24                                     	mov    rdx,QWORD PTR [r12]
   141502b43:	48 89 54 24 78                                  	mov    QWORD PTR [rsp+0x78],rdx
   141502b48:	45 33 c0                                        	xor    r8d,r8d
   141502b4b:	44 89 44 24 64                                  	mov    DWORD PTR [rsp+0x64],r8d
   141502b50:	4c 8d 8a 40 06 00 00                            	lea    r9,[rdx+0x640]
   141502b57:	4c 89 4d 88                                     	mov    QWORD PTR [rbp-0x78],r9
   141502b5b:	45 39 01                                        	cmp    DWORD PTR [r9],r8d
   141502b5e:	0f 8e 85 04 00 00                               	jle    0x141502fe9
   141502b64:	44 0f b7 eb                                     	movzx  r13d,bx
   141502b68:	44 89 6d 90                                     	mov    DWORD PTR [rbp-0x70],r13d
   141502b6c:	40 88 7c 24 6c                                  	mov    BYTE PTR [rsp+0x6c],dil
   141502b71:	44 0f b6 e7                                     	movzx  r12d,dil
   141502b75:	66 66 66 0f 1f 84 00 00 00 00 00                	data16 data16 nop WORD PTR [rax+rax*1+0x0]
   141502b80:	4c 8b 3a                                        	mov    r15,QWORD PTR [rdx]
   141502b83:	4c 89 7d 80                                     	mov    QWORD PTR [rbp-0x80],r15
   141502b87:	4c 3b fe                                        	cmp    r15,rsi
   141502b8a:	0f 84 2f 04 00 00                               	je     0x141502fbf
   141502b90:	48 8b 86 d0 09 00 00                            	mov    rax,QWORD PTR [rsi+0x9d0]
   141502b97:	48 8b 8e d8 09 00 00                            	mov    rcx,QWORD PTR [rsi+0x9d8]
   141502b9e:	66 90                                           	xchg   ax,ax
   141502ba0:	48 3b c1                                        	cmp    rax,rcx
   141502ba3:	73 15                                           	jae    0x141502bba
   141502ba5:	8b 10                                           	mov    edx,DWORD PTR [rax]
   141502ba7:	41 39 97 30 01 00 00                            	cmp    DWORD PTR [r15+0x130],edx
   141502bae:	0f 84 06 04 00 00                               	je     0x141502fba
   141502bb4:	48 83 c0 04                                     	add    rax,0x4
   141502bb8:	eb e6                                           	jmp    0x141502ba0
   141502bba:	83 3d 77 16 3c 00 01                            	cmp    DWORD PTR [rip+0x3c1677],0x1        # 0x1418c4238
   141502bc1:	75 3d                                           	jne    0x141502c00
   141502bc3:	83 be b4 04 00 00 00                            	cmp    DWORD PTR [rsi+0x4b4],0x0
   141502bca:	75 0d                                           	jne    0x141502bd9
   141502bcc:	83 be b8 04 00 00 00                            	cmp    DWORD PTR [rsi+0x4b8],0x0
   141502bd3:	0f 84 e1 03 00 00                               	je     0x141502fba
   141502bd9:	48 83 be c8 13 00 00 00                         	cmp    QWORD PTR [rsi+0x13c8],0x0
   141502be1:	74 0c                                           	je     0x141502bef
   141502be3:	f7 86 18 01 00 00 00 00 80 00                   	test   DWORD PTR [rsi+0x118],0x800000
   141502bed:	74 11                                           	je     0x141502c00
   141502bef:	48 8b ce                                        	mov    rcx,rsi
   141502bf2:	e8 89 3a f0 ff                                  	call   0x141406680
   141502bf7:	44 8b 44 24 64                                  	mov    r8d,DWORD PTR [rsp+0x64]
   141502bfc:	4c 8b 4d 88                                     	mov    r9,QWORD PTR [rbp-0x78]
   141502c00:	48 8b 8e 08 12 00 00                            	mov    rcx,QWORD PTR [rsi+0x1208]
   141502c07:	48 85 c9                                        	test   rcx,rcx
   141502c0a:	74 6e                                           	je     0x141502c7a
   141502c0c:	49 8b 87 08 12 00 00                            	mov    rax,QWORD PTR [r15+0x1208]
   141502c13:	48 85 c0                                        	test   rax,rax
   141502c16:	74 0c                                           	je     0x141502c24
   141502c18:	8b 40 44                                        	mov    eax,DWORD PTR [rax+0x44]
   141502c1b:	39 41 44                                        	cmp    DWORD PTR [rcx+0x44],eax
   141502c1e:	0f 84 96 03 00 00                               	je     0x141502fba
   141502c24:	8b 59 04                                        	mov    ebx,DWORD PTR [rcx+0x4]
   141502c27:	83 fb ff                                        	cmp    ebx,0xffffffff
   141502c2a:	74 4e                                           	je     0x141502c7a
   141502c2c:	41 3b 9f 40 01 00 00                            	cmp    ebx,DWORD PTR [r15+0x140]
   141502c33:	74 31                                           	je     0x141502c66
   141502c35:	4d 8d 87 74 12 00 00                            	lea    r8,[r15+0x1274]
   141502c3c:	41 8b 97 30 0c 00 00                            	mov    edx,DWORD PTR [r15+0xc30]
   141502c43:	48 8d 0d ce fe 01 01                            	lea    rcx,[rip+0x101fece]        # 0x142522b18
   141502c4a:	e8 b1 b1 66 ff                                  	call   0x140b6de00
   141502c4f:	48 85 c0                                        	test   rax,rax
   141502c52:	74 26                                           	je     0x141502c7a
   141502c54:	33 d2                                           	xor    edx,edx
   141502c56:	44 8b c3                                        	mov    r8d,ebx
   141502c59:	48 8b c8                                        	mov    rcx,rax
   141502c5c:	e8 af f4 6a ff                                  	call   0x140bb2110
   141502c61:	66 85 c0                                        	test   ax,ax
   141502c64:	74 14                                           	je     0x141502c7a
   141502c66:	4d 8b c7                                        	mov    r8,r15
   141502c69:	48 8b d6                                        	mov    rdx,rsi
   141502c6c:	e8 2f db ff ff                                  	call   0x1415007a0
   141502c71:	83 f8 ff                                        	cmp    eax,0xffffffff
   141502c74:	0f 84 37 03 00 00                               	je     0x141502fb1

; Range gates, line of sight, candidate limits and previous IDs  [0x141502e65, 0x1415031a5)
   141502e65:	41 83 fe e6                                     	cmp    r14d,0xffffffe6
   141502e69:	0f 8c 42 01 00 00                               	jl     0x141502fb1
   141502e6f:	83 fb e6                                        	cmp    ebx,0xffffffe6
   141502e72:	0f 8c 39 01 00 00                               	jl     0x141502fb1
   141502e78:	83 ff e6                                        	cmp    edi,0xffffffe6
   141502e7b:	0f 8c 30 01 00 00                               	jl     0x141502fb1
   141502e81:	41 83 fe 1a                                     	cmp    r14d,0x1a
   141502e85:	0f 8f 26 01 00 00                               	jg     0x141502fb1
   141502e8b:	83 fb 1a                                        	cmp    ebx,0x1a
   141502e8e:	0f 8f 1d 01 00 00                               	jg     0x141502fb1
   141502e94:	83 ff 1a                                        	cmp    edi,0x1a
   141502e97:	0f 8f 14 01 00 00                               	jg     0x141502fb1
   141502e9d:	c7 44 24 30 00 00 00 00                         	mov    DWORD PTR [rsp+0x30],0x0
   141502ea5:	66 44 89 5c 24 28                               	mov    WORD PTR [rsp+0x28],r11w
   141502eab:	66 44 89 54 24 20                               	mov    WORD PTR [rsp+0x20],r10w
   141502eb1:	e8 3a 83 5a ff                                  	call   0x140aab1f0
   141502eb6:	84 c0                                           	test   al,al
   141502eb8:	0f 84 f3 00 00 00                               	je     0x141502fb1
   141502ebe:	44 8b ff                                        	mov    r15d,edi
   141502ec1:	41 f7 df                                        	neg    r15d
   141502ec4:	44 0f 48 ff                                     	cmovs  r15d,edi
   141502ec8:	8b c3                                           	mov    eax,ebx
   141502eca:	f7 d8                                           	neg    eax
   141502ecc:	0f 48 c3                                        	cmovs  eax,ebx
   141502ecf:	44 03 f8                                        	add    r15d,eax
   141502ed2:	41 8b c6                                        	mov    eax,r14d
   141502ed5:	f7 d8                                           	neg    eax
   141502ed7:	41 0f 48 c6                                     	cmovs  eax,r14d
   141502edb:	44 03 f8                                        	add    r15d,eax
   141502ede:	4c 8b 75 80                                     	mov    r14,QWORD PTR [rbp-0x80]
   141502ee2:	41 f7 86 10 01 00 00 00 00 04 00                	test   DWORD PTR [r14+0x110],0x40000
   141502eed:	74 19                                           	je     0x141502f08
   141502eef:	80 7d 00 00                                     	cmp    BYTE PTR [rbp+0x0],0x0
   141502ef3:	74 13                                           	je     0x141502f08
   141502ef5:	49 8b ce                                        	mov    rcx,r14
   141502ef8:	e8 c3 83 ea ff                                  	call   0x1413ab2c0
   141502efd:	84 c0                                           	test   al,al
   141502eff:	75 07                                           	jne    0x141502f08
   141502f01:	33 d2                                           	xor    edx,edx
   141502f03:	e8 58 bc e7 ff                                  	call   0x14137eb60
   141502f08:	8b 95 20 0d 00 00                               	mov    edx,DWORD PTR [rbp+0xd20]
   141502f0e:	b8 c8 00 00 00                                  	mov    eax,0xc8
   141502f13:	3b d0                                           	cmp    edx,eax
   141502f15:	7c 1f                                           	jl     0x141502f36
   141502f17:	8d 4a ff                                        	lea    ecx,[rdx-0x1]
   141502f1a:	48 63 c1                                        	movsxd rax,ecx
   141502f1d:	48 03 c0                                        	add    rax,rax
   141502f20:	44 39 bc c5 a8 00 00 00                         	cmp    DWORD PTR [rbp+rax*8+0xa8],r15d
   141502f28:	0f 8e 83 00 00 00                               	jle    0x141502fb1
   141502f2e:	8b d1                                           	mov    edx,ecx
   141502f30:	89 8d 20 0d 00 00                               	mov    DWORD PTR [rbp+0xd20],ecx
   141502f36:	48 63 ca                                        	movsxd rcx,edx
   141502f39:	48 8b c1                                        	mov    rax,rcx
   141502f3c:	48 03 c0                                        	add    rax,rax
   141502f3f:	4c 89 b4 c5 a0 00 00 00                         	mov    QWORD PTR [rbp+rax*8+0xa0],r14
   141502f47:	44 89 bc c5 a8 00 00 00                         	mov    DWORD PTR [rbp+rax*8+0xa8],r15d
   141502f4f:	ff 85 20 0d 00 00                               	inc    DWORD PTR [rbp+0xd20]
   141502f55:	85 d2                                           	test   edx,edx
   141502f57:	7e 58                                           	jle    0x141502fb1
   141502f59:	0f 1f 80 00 00 00 00                            	nop    DWORD PTR [rax+0x0]
   141502f60:	44 8b c1                                        	mov    r8d,ecx
   141502f63:	8b d1                                           	mov    edx,ecx
   141502f65:	48 03 d2                                        	add    rdx,rdx
   141502f68:	8b c9                                           	mov    ecx,ecx
   141502f6a:	48 d1 e9                                        	shr    rcx,1
   141502f6d:	48 03 c9                                        	add    rcx,rcx
   141502f70:	8b 84 d5 a8 00 00 00                            	mov    eax,DWORD PTR [rbp+rdx*8+0xa8]
   141502f77:	39 84 cd a8 00 00 00                            	cmp    DWORD PTR [rbp+rcx*8+0xa8],eax
   141502f7e:	7e 31                                           	jle    0x141502fb1
   141502f80:	41 d1 e8                                        	shr    r8d,1
   141502f83:	41 8b c8                                        	mov    ecx,r8d
   141502f86:	41 8b c0                                        	mov    eax,r8d
   141502f89:	48 03 c0                                        	add    rax,rax
   141502f8c:	0f 10 8c c5 a0 00 00 00                         	movups xmm1,XMMWORD PTR [rbp+rax*8+0xa0]
   141502f94:	0f 10 84 d5 a0 00 00 00                         	movups xmm0,XMMWORD PTR [rbp+rdx*8+0xa0]
   141502f9c:	0f 11 84 c5 a0 00 00 00                         	movups XMMWORD PTR [rbp+rax*8+0xa0],xmm0
   141502fa4:	0f 11 8c d5 a0 00 00 00                         	movups XMMWORD PTR [rbp+rdx*8+0xa0],xmm1
   141502fac:	45 85 c0                                        	test   r8d,r8d
   141502faf:	75 af                                           	jne    0x141502f60
   141502fb1:	44 8b 44 24 64                                  	mov    r8d,DWORD PTR [rsp+0x64]
   141502fb6:	4c 8b 4d 88                                     	mov    r9,QWORD PTR [rbp-0x78]
   141502fba:	48 8b 54 24 78                                  	mov    rdx,QWORD PTR [rsp+0x78]
   141502fbf:	41 ff c0                                        	inc    r8d
   141502fc2:	44 89 44 24 64                                  	mov    DWORD PTR [rsp+0x64],r8d
   141502fc7:	48 83 c2 08                                     	add    rdx,0x8
   141502fcb:	48 89 54 24 78                                  	mov    QWORD PTR [rsp+0x78],rdx
   141502fd0:	45 3b 01                                        	cmp    r8d,DWORD PTR [r9]
   141502fd3:	0f 8c a7 fb ff ff                               	jl     0x141502b80
   141502fd9:	4c 8b 65 08                                     	mov    r12,QWORD PTR [rbp+0x8]
   141502fdd:	4c 8b 6d e0                                     	mov    r13,QWORD PTR [rbp-0x20]
   141502fe1:	8b 5d 90                                        	mov    ebx,DWORD PTR [rbp-0x70]
   141502fe4:	0f b6 7c 24 6c                                  	movzx  edi,BYTE PTR [rsp+0x6c]
   141502fe9:	49 83 c4 08                                     	add    r12,0x8
   141502fed:	e9 40 fb ff ff                                  	jmp    0x141502b32
   141502ff2:	4c 8b 7d 80                                     	mov    r15,QWORD PTR [rbp-0x80]
   141502ff6:	44 0f b6 64 24 6c                               	movzx  r12d,BYTE PTR [rsp+0x6c]
   141502ffc:	44 8b 6d 90                                     	mov    r13d,DWORD PTR [rbp-0x70]
   141503000:	48 8b 75 a0                                     	mov    rsi,QWORD PTR [rbp-0x60]
   141503004:	45 0f bf b7 a8 00 00 00                         	movsx  r14d,WORD PTR [r15+0xa8]
   14150300c:	0f bf 86 a8 00 00 00                            	movsx  eax,WORD PTR [rsi+0xa8]
   141503013:	44 2b f0                                        	sub    r14d,eax
   141503016:	41 8d 46 1a                                     	lea    eax,[r14+0x1a]
   14150301a:	83 f8 34                                        	cmp    eax,0x34
   14150301d:	77 92                                           	ja     0x141502fb1
   14150301f:	41 0f bf bf aa 00 00 00                         	movsx  edi,WORD PTR [r15+0xaa]
   141503027:	0f bf 86 aa 00 00 00                            	movsx  eax,WORD PTR [rsi+0xaa]
   14150302e:	2b f8                                           	sub    edi,eax
   141503030:	8d 47 1a                                        	lea    eax,[rdi+0x1a]
   141503033:	83 f8 33                                        	cmp    eax,0x33
   141503036:	0f 87 75 ff ff ff                               	ja     0x141502fb1
   14150303c:	41 0f bf 8f ac 00 00 00                         	movsx  ecx,WORD PTR [r15+0xac]
   141503044:	0f bf 86 ac 00 00 00                            	movsx  eax,WORD PTR [rsi+0xac]
   14150304b:	2b c8                                           	sub    ecx,eax
   14150304d:	8d 41 1a                                        	lea    eax,[rcx+0x1a]
   141503050:	83 f8 34                                        	cmp    eax,0x34
   141503053:	0f 87 58 ff ff ff                               	ja     0x141502fb1
   141503059:	44 8b f9                                        	mov    r15d,ecx
   14150305c:	41 f7 df                                        	neg    r15d
   14150305f:	44 0f 48 f9                                     	cmovs  r15d,ecx
   141503063:	8b c7                                           	mov    eax,edi
   141503065:	f7 d8                                           	neg    eax
   141503067:	0f 48 c7                                        	cmovs  eax,edi
   14150306a:	44 03 f8                                        	add    r15d,eax
   14150306d:	41 8b c6                                        	mov    eax,r14d
   141503070:	f7 d8                                           	neg    eax
   141503072:	41 0f 48 c6                                     	cmovs  eax,r14d
   141503076:	44 03 f8                                        	add    r15d,eax
   141503079:	44 89 7d c8                                     	mov    DWORD PTR [rbp-0x38],r15d
   14150307d:	48 8b 5d 80                                     	mov    rbx,QWORD PTR [rbp-0x80]
   141503081:	66 83 bb 00 08 00 00 00                         	cmp    WORD PTR [rbx+0x800],0x0
   141503089:	7f 61                                           	jg     0x1415030ec
   14150308b:	0f be 8b 30 14 00 00                            	movsx  ecx,BYTE PTR [rbx+0x1430]
   141503092:	85 c9                                           	test   ecx,ecx
   141503094:	74 56                                           	je     0x1415030ec
   141503096:	83 e9 01                                        	sub    ecx,0x1
   141503099:	74 2f                                           	je     0x1415030ca
   14150309b:	83 f9 01                                        	cmp    ecx,0x1
   14150309e:	74 2a                                           	je     0x1415030ca
   1415030a0:	44 0f b7 83 2c 01 00 00                         	movzx  r8d,WORD PTR [rbx+0x12c]
   1415030a8:	0f b7 93 a4 00 00 00                            	movzx  edx,WORD PTR [rbx+0xa4]
   1415030af:	48 8d 0d f2 27 01 01                            	lea    rcx,[rip+0x10127f2]        # 0x1425158a8
   1415030b6:	e8 25 b2 21 ff                                  	call   0x14071e2e0
   1415030bb:	84 c0                                           	test   al,al
   1415030bd:	74 26                                           	je     0x1415030e5
   1415030bf:	3c 22                                           	cmp    al,0x22
   1415030c1:	74 0b                                           	je     0x1415030ce
   1415030c3:	c6 83 30 14 00 00 01                            	mov    BYTE PTR [rbx+0x1430],0x1
   1415030ca:	b2 01                                           	mov    dl,0x1
   1415030cc:	eb 20                                           	jmp    0x1415030ee
   1415030ce:	c6 83 30 14 00 00 02                            	mov    BYTE PTR [rbx+0x1430],0x2
   1415030d5:	48 8b 03                                        	mov    rax,QWORD PTR [rbx]
   1415030d8:	48 8b cb                                        	mov    rcx,rbx
   1415030db:	ff 50 10                                        	call   QWORD PTR [rax+0x10]
   1415030de:	84 c0                                           	test   al,al
   1415030e0:	0f 95 c2                                        	setne  dl
   1415030e3:	eb 09                                           	jmp    0x1415030ee
   1415030e5:	c6 83 30 14 00 00 00                            	mov    BYTE PTR [rbx+0x1430],0x0
   1415030ec:	32 d2                                           	xor    dl,dl
   1415030ee:	49 63 c6                                        	movsxd rax,r14d
   1415030f1:	48 6b c8 35                                     	imul   rcx,rax,0x35
   1415030f5:	48 63 c7                                        	movsxd rax,edi
   1415030f8:	48 03 c8                                        	add    rcx,rax
   1415030fb:	48 8d 05 4e 72 ef 00                            	lea    rax,[rip+0xef724e]        # 0x1423fa350  ; world
   141503102:	0f b7 9c 48 fc 76 11 00                         	movzx  ebx,WORD PTR [rax+rcx*2+0x1176fc]
   14150310a:	66 89 5c 24 70                                  	mov    WORD PTR [rsp+0x70],bx
   14150310f:	0f b7 45 10                                     	movzx  eax,WORD PTR [rbp+0x10]
   141503113:	84 d2                                           	test   dl,dl
   141503115:	66 0f 45 45 94                                  	cmovne ax,WORD PTR [rbp-0x6c]
   14150311a:	66 3b d8                                        	cmp    bx,ax
   14150311d:	0f 8f 8e fe ff ff                               	jg     0x141502fb1
   141503123:	8b 45 c0                                        	mov    eax,DWORD PTR [rbp-0x40]
   141503126:	89 44 24 30                                     	mov    DWORD PTR [rsp+0x30],eax
   14150312a:	0f b7 86 ac 00 00 00                            	movzx  eax,WORD PTR [rsi+0xac]
   141503131:	66 89 44 24 28                                  	mov    WORD PTR [rsp+0x28],ax
   141503136:	0f b7 86 aa 00 00 00                            	movzx  eax,WORD PTR [rsi+0xaa]
   14150313d:	66 89 44 24 20                                  	mov    WORD PTR [rsp+0x20],ax
   141503142:	44 0f b7 8e a8 00 00 00                         	movzx  r9d,WORD PTR [rsi+0xa8]
   14150314a:	48 8b 45 80                                     	mov    rax,QWORD PTR [rbp-0x80]
   14150314e:	44 0f b7 80 ac 00 00 00                         	movzx  r8d,WORD PTR [rax+0xac]
   141503156:	0f b7 90 aa 00 00 00                            	movzx  edx,WORD PTR [rax+0xaa]
   14150315d:	0f b7 88 a8 00 00 00                            	movzx  ecx,WORD PTR [rax+0xa8]
   141503164:	e8 87 80 5a ff                                  	call   0x140aab1f0
   141503169:	84 c0                                           	test   al,al
   14150316b:	0f 84 40 fe ff ff                               	je     0x141502fb1
   141503171:	33 c0                                           	xor    eax,eax
   141503173:	48 8b 55 40                                     	mov    rdx,QWORD PTR [rbp+0x40]
   141503177:	48 85 d2                                        	test   rdx,rdx
   14150317a:	7e 29                                           	jle    0x1415031a5
   14150317c:	48 8b 4d 80                                     	mov    rcx,QWORD PTR [rbp-0x80]
   141503180:	8b 89 30 01 00 00                               	mov    ecx,DWORD PTR [rcx+0x130]
   141503186:	66 66 0f 1f 84 00 00 00 00 00                   	data16 nop WORD PTR [rax+rax*1+0x0]
   141503190:	39 8c 85 30 0d 00 00                            	cmp    DWORD PTR [rbp+rax*4+0xd30],ecx
   141503197:	0f 84 41 fd ff ff                               	je     0x141502ede
   14150319d:	48 ff c0                                        	inc    rax
   1415031a0:	48 3b c2                                        	cmp    rax,rdx
   1415031a3:	7c eb                                           	jl     0x141503190

; Random branch, store detected IDs and result pointers  [0x141503869, 0x14150390e)
   141503869:	83 3d c8 09 3c 00 01                            	cmp    DWORD PTR [rip+0x3c09c8],0x1        # 0x1418c4238
   141503870:	0f 84 20 01 00 00                               	je     0x141503996
   141503876:	e8 b5 e3 9c ff                                  	call   0x140ed1c30
   14150387b:	44 8b c0                                        	mov    r8d,eax
   14150387e:	41 be 03 00 00 00                               	mov    r14d,0x3
   141503884:	41 8b c6                                        	mov    eax,r14d
   141503887:	41 f7 e0                                        	mul    r8d
   14150388a:	41 8b c8                                        	mov    ecx,r8d
   14150388d:	2b ca                                           	sub    ecx,edx
   14150388f:	d1 e9                                           	shr    ecx,1
   141503891:	03 ca                                           	add    ecx,edx
   141503893:	c1 e9 1e                                        	shr    ecx,0x1e
   141503896:	69 c9 ff ff ff 7f                               	imul   ecx,ecx,0x7fffffff
   14150389c:	44 2b c1                                        	sub    r8d,ecx
   14150389f:	41 81 f8 29 5c 8f 02                            	cmp    r8d,0x28f5c29
   1415038a6:	0f 82 f0 00 00 00                               	jb     0x14150399c
   1415038ac:	48 8d 95 a0 00 00 00                            	lea    rdx,[rbp+0xa0]
   1415038b3:	4c 8d 86 c4 0e 00 00                            	lea    r8,[rsi+0xec4]
   1415038ba:	48 8b 5d d0                                     	mov    rbx,QWORD PTR [rbp-0x30]
   1415038be:	4c 8d 4b 20                                     	lea    r9,[rbx+0x20]
   1415038c2:	44 8b bd 20 0d 00 00                            	mov    r15d,DWORD PTR [rbp+0xd20]
   1415038c9:	45 85 ff                                        	test   r15d,r15d
   1415038cc:	7e 24                                           	jle    0x1415038f2
   1415038ce:	45 8b d7                                        	mov    r10d,r15d
   1415038d1:	48 8b 0a                                        	mov    rcx,QWORD PTR [rdx]
   1415038d4:	8b 81 30 01 00 00                               	mov    eax,DWORD PTR [rcx+0x130]
   1415038da:	41 89 00                                        	mov    DWORD PTR [r8],eax
   1415038dd:	49 89 09                                        	mov    QWORD PTR [r9],rcx
   1415038e0:	48 8d 52 10                                     	lea    rdx,[rdx+0x10]
   1415038e4:	4d 8d 40 04                                     	lea    r8,[r8+0x4]
   1415038e8:	4d 8d 49 08                                     	lea    r9,[r9+0x8]
   1415038ec:	49 83 ea 01                                     	sub    r10,0x1
   1415038f0:	75 df                                           	jne    0x1415038d1
   1415038f2:	44 89 be e4 11 00 00                            	mov    DWORD PTR [rsi+0x11e4],r15d
   1415038f9:	44 89 bb 60 06 00 00                            	mov    DWORD PTR [rbx+0x660],r15d
   141503900:	83 3d 31 09 3c 00 01                            	cmp    DWORD PTR [rip+0x3c0931],0x1        # 0x1418c4238
   141503907:	74 30                                           	je     0x141503939
   141503909:	e8 22 e3 9c ff                                  	call   0x140ed1c30

; Conditional per-unit try_lock and unlock  [0x141503e5b, 0x141503edc)
   141503e5b:	4c 8b 65 58                                     	mov    r12,QWORD PTR [rbp+0x58]
   141503e5f:	83 3d d2 03 3c 00 00                            	cmp    DWORD PTR [rip+0x3c03d2],0x0        # 0x1418c4238
   141503e66:	75 74                                           	jne    0x141503edc
   141503e68:	f6 81 ec 00 00 00 02                            	test   BYTE PTR [rcx+0xec],0x2
   141503e6f:	75 6b                                           	jne    0x141503edc
   141503e71:	83 b9 d0 00 00 00 ff                            	cmp    DWORD PTR [rcx+0xd0],0xffffffff
   141503e78:	75 62                                           	jne    0x141503edc
   141503e7a:	48 8b cb                                        	mov    rcx,rbx
   141503e7d:	e8 3e 74 ea ff                                  	call   0x1413ab2c0
   141503e82:	84 c0                                           	test   al,al
   141503e84:	75 13                                           	jne    0x141503e99
   141503e86:	8b 83 40 01 00 00                               	mov    eax,DWORD PTR [rbx+0x140]
   141503e8c:	83 f8 ff                                        	cmp    eax,0xffffffff
   141503e8f:	74 4b                                           	je     0x141503edc
   141503e91:	3b 05 39 86 eb 00                               	cmp    eax,DWORD PTR [rip+0xeb8639]        # 0x1423bc4d0
   141503e97:	75 43                                           	jne    0x141503edc
   141503e99:	4c 8d ab 48 14 00 00                            	lea    r13,[rbx+0x1448]
   141503ea0:	49 8b cd                                        	mov    rcx,r13
   141503ea3:	ff 15 57 14 10 00                               	call   QWORD PTR [rip+0x101457]        # 0x141605300  ; _Mtx_trylock
   141503ea9:	8b f8                                           	mov    edi,eax
   141503eab:	85 c0                                           	test   eax,eax
   141503ead:	0f 94 c2                                        	sete   dl
   141503eb0:	4c 89 6d 70                                     	mov    QWORD PTR [rbp+0x70],r13
   141503eb4:	88 55 78                                        	mov    BYTE PTR [rbp+0x78],dl
   141503eb7:	85 c0                                           	test   eax,eax
   141503eb9:	75 14                                           	jne    0x141503ecf
   141503ebb:	45 0f b7 84 24 f0 00 00 00                      	movzx  r8d,WORD PTR [r12+0xf0]
   141503ec4:	33 d2                                           	xor    edx,edx
   141503ec6:	48 8b cb                                        	mov    rcx,rbx
   141503ec9:	e8 d2 e8 ef ff                                  	call   0x1414027a0
   141503ece:	90                                              	nop
   141503ecf:	85 ff                                           	test   edi,edi
   141503ed1:	75 09                                           	jne    0x141503edc
   141503ed3:	49 8b cd                                        	mov    rcx,r13
   141503ed6:	ff 15 34 16 10 00                               	call   QWORD PTR [rip+0x101634]        # 0x141605510  ; _Mtx_unlock

; Consumer reads count and candidate pointers  [0x141506107, 0x14150614c)
   141506107:	8b 81 60 06 00 00                               	mov    eax,DWORD PTR [rcx+0x660]
   14150610d:	85 c0                                           	test   eax,eax
   14150610f:	75 12                                           	jne    0x141506123
   141506111:	c7 03 ff ff ff ff                               	mov    DWORD PTR [rbx],0xffffffff
   141506117:	c7 43 0c ff ff ff ff                            	mov    DWORD PTR [rbx+0xc],0xffffffff
   14150611e:	e9 6b ff ff ff                                  	jmp    0x14150608e
   141506123:	41 b6 01                                        	mov    r14b,0x1
   141506126:	48 8d 79 20                                     	lea    rdi,[rcx+0x20]
   14150612a:	41 8b f4                                        	mov    esi,r12d
   14150612d:	85 c0                                           	test   eax,eax
   14150612f:	0f 8e db 00 00 00                               	jle    0x141506210
   141506135:	4c 8b e9                                        	mov    r13,rcx
   141506138:	0f 1f 84 00 00 00 00 00                         	nop    DWORD PTR [rax+rax*1+0x0]
   141506140:	48 8b 0f                                        	mov    rcx,QWORD PTR [rdi]
   141506143:	49 3b cf                                        	cmp    rcx,r15
   141506146:	0f 85 a4 00 00 00                               	jne    0x1415061f0
