; Counters, flags, context blocks and threading switch  [0x140dc15bd, 0x140dc1666)
   140dc15bd:	8b 8e 10 01 00 00                               	mov    ecx,DWORD PTR [rsi+0x110]
   140dc15c3:	f7 c1 00 00 01 02                               	test   ecx,0x2010000
   140dc15c9:	75 67                                           	jne    0x140dc1632
   140dc15cb:	8b 86 f0 07 00 00                               	mov    eax,DWORD PTR [rsi+0x7f0]
   140dc15d1:	85 c0                                           	test   eax,eax
   140dc15d3:	7e 0a                                           	jle    0x140dc15df
   140dc15d5:	ff c8                                           	dec    eax
   140dc15d7:	89 86 f0 07 00 00                               	mov    DWORD PTR [rsi+0x7f0],eax
   140dc15dd:	eb 04                                           	jmp    0x140dc15e3
   140dc15df:	0f ba e9 0e                                     	bts    ecx,0xe
   140dc15e3:	8b 86 ec 07 00 00                               	mov    eax,DWORD PTR [rsi+0x7ec]
   140dc15e9:	85 c0                                           	test   eax,eax
   140dc15eb:	7e 0d                                           	jle    0x140dc15fa
   140dc15ed:	83 e1 fe                                        	and    ecx,0xfffffffe
   140dc15f0:	ff c8                                           	dec    eax
   140dc15f2:	89 86 ec 07 00 00                               	mov    DWORD PTR [rsi+0x7ec],eax
   140dc15f8:	eb 32                                           	jmp    0x140dc162c
   140dc15fa:	66 83 be 00 08 00 00 00                         	cmp    WORD PTR [rsi+0x800],0x0
   140dc1602:	7f 25                                           	jg     0x140dc1629
   140dc1604:	66 83 be 04 08 00 00 0a                         	cmp    WORD PTR [rsi+0x804],0xa
   140dc160c:	7d 1b                                           	jge    0x140dc1629
   140dc160e:	83 be 78 09 00 00 64                            	cmp    DWORD PTR [rsi+0x978],0x64
   140dc1615:	7d 12                                           	jge    0x140dc1629
   140dc1617:	83 c9 01                                        	or     ecx,0x1
   140dc161a:	89 8e 10 01 00 00                               	mov    DWORD PTR [rsi+0x110],ecx
   140dc1620:	83 be d8 03 00 00 ff                            	cmp    DWORD PTR [rsi+0x3d8],0xffffffff
   140dc1627:	74 09                                           	je     0x140dc1632
   140dc1629:	83 e1 fe                                        	and    ecx,0xfffffffe
   140dc162c:	89 8e 10 01 00 00                               	mov    DWORD PTR [rsi+0x110],ecx
   140dc1632:	49 83 ee 01                                     	sub    r14,0x1
   140dc1636:	0f 89 a4 fd ff ff                               	jns    0x140dc13e0
   140dc163c:	48 8d 0d cd c8 64 01                            	lea    rcx,[rip+0x164c8cd]        # 0x14240df10  ; world.units.all
   140dc1643:	e8 e8 51 65 00                                  	call   0x141416830
   140dc1648:	83 3d a1 84 5f 01 02                            	cmp    DWORD PTR [rip+0x15f84a1],0x2        # 0x1423b9af0
   140dc164f:	0f 8e dc 03 00 00                               	jle    0x140dc1a31
   140dc1655:	48 8b 05 8c 84 5f 01                            	mov    rax,QWORD PTR [rip+0x15f848c]        # 0x1423b9ae8  ; settings flags
   140dc165c:	f6 40 02 10                                     	test   BYTE PTR [rax+0x2],0x10
   140dc1660:	0f 84 cb 03 00 00                               	je     0x140dc1a31

; Filter, partition and prepare active units  [0x140dc1743, 0x140dc1981)
   140dc1743:	4c 8b cf                                        	mov    r9,rdi
   140dc1746:	48 8b 15 e3 c7 64 01                            	mov    rdx,QWORD PTR [rip+0x164c7e3]        # 0x14240df30  ; world.units.active.end
   140dc174d:	48 8b 05 d4 c7 64 01                            	mov    rax,QWORD PTR [rip+0x164c7d4]        # 0x14240df28  ; world.units.active.begin
   140dc1754:	48 8b d9                                        	mov    rbx,rcx
   140dc1757:	48 3b c2                                        	cmp    rax,rdx
   140dc175a:	74 3d                                           	je     0x140dc1799
   140dc175c:	0f 1f 40 00                                     	nop    DWORD PTR [rax+0x0]
   140dc1760:	48 8b 08                                        	mov    rcx,QWORD PTR [rax]
   140dc1763:	f7 81 10 01 00 00 02 00 01 00                   	test   DWORD PTR [rcx+0x110],0x10002
   140dc176d:	75 13                                           	jne    0x140dc1782
   140dc176f:	f7 81 18 01 00 00 00 02 00 00                   	test   DWORD PTR [rcx+0x118],0x200
   140dc1779:	75 07                                           	jne    0x140dc1782
   140dc177b:	48 89 0b                                        	mov    QWORD PTR [rbx],rcx
   140dc177e:	48 83 c3 08                                     	add    rbx,0x8
   140dc1782:	48 83 c0 08                                     	add    rax,0x8
   140dc1786:	48 3b c2                                        	cmp    rax,rdx
   140dc1789:	75 d5                                           	jne    0x140dc1760
   140dc178b:	48 8b 3d 26 36 90 01                            	mov    rdi,QWORD PTR [rip+0x1903626]        # 0x1426c4db8
   140dc1792:	48 8b 0d 17 36 90 01                            	mov    rcx,QWORD PTR [rip+0x1903617]        # 0x1426c4db0
   140dc1799:	49 3b d9                                        	cmp    rbx,r9
   140dc179c:	74 22                                           	je     0x140dc17c0
   140dc179e:	49 2b f9                                        	sub    rdi,r9
   140dc17a1:	4c 8b c7                                        	mov    r8,rdi
   140dc17a4:	49 8b d1                                        	mov    rdx,r9
   140dc17a7:	48 8b cb                                        	mov    rcx,rbx
   140dc17aa:	e8 db 75 79 00                                  	call   0x141558d8a
   140dc17af:	48 03 fb                                        	add    rdi,rbx
   140dc17b2:	48 89 3d ff 35 90 01                            	mov    QWORD PTR [rip+0x19035ff],rdi        # 0x1426c4db8
   140dc17b9:	48 8b 0d f0 35 90 01                            	mov    rcx,QWORD PTR [rip+0x19035f0]        # 0x1426c4db0
   140dc17c0:	4c 8b cf                                        	mov    r9,rdi
   140dc17c3:	4c 8b c1                                        	mov    r8,rcx
   140dc17c6:	48 8d 8d f0 05 00 00                            	lea    rcx,[rbp+0x5f0]
   140dc17cd:	e8 5e 8a 02 00                                  	call   0x140dea230
   140dc17d2:	90                                              	nop
   140dc17d3:	48 8b 9d f0 05 00 00                            	mov    rbx,QWORD PTR [rbp+0x5f0]
   140dc17da:	48 8b fb                                        	mov    rdi,rbx
   140dc17dd:	48 8b 35 d4 35 90 01                            	mov    rsi,QWORD PTR [rip+0x19035d4]        # 0x1426c4db8
   140dc17e4:	48 3b de                                        	cmp    rbx,rsi
   140dc17e7:	74 1f                                           	je     0x140dc1808
   140dc17e9:	0f 1f 80 00 00 00 00                            	nop    DWORD PTR [rax+0x0]
   140dc17f0:	48 8b 0f                                        	mov    rcx,QWORD PTR [rdi]
   140dc17f3:	e8 98 f5 5a 00                                  	call   0x141370d90
   140dc17f8:	48 83 c7 08                                     	add    rdi,0x8
   140dc17fc:	48 3b fe                                        	cmp    rdi,rsi
   140dc17ff:	75 ef                                           	jne    0x140dc17f0
   140dc1801:	48 8b 35 b0 35 90 01                            	mov    rsi,QWORD PTR [rip+0x19035b0]        # 0x1426c4db8
   140dc1808:	48 3b de                                        	cmp    rbx,rsi
   140dc180b:	74 0a                                           	je     0x140dc1817
   140dc180d:	48 8b f3                                        	mov    rsi,rbx
   140dc1810:	48 89 1d a1 35 90 01                            	mov    QWORD PTR [rip+0x19035a1],rbx        # 0x1426c4db8
   140dc1817:	4c 8b ce                                        	mov    r9,rsi
   140dc181a:	4c 8b 05 8f 35 90 01                            	mov    r8,QWORD PTR [rip+0x190358f]        # 0x1426c4db0
   140dc1821:	48 8d 8d f0 05 00 00                            	lea    rcx,[rbp+0x5f0]
   140dc1828:	e8 53 8c 02 00                                  	call   0x140dea480
   140dc182d:	48 8b 18                                        	mov    rbx,QWORD PTR [rax]
   140dc1830:	48 8b 35 81 35 90 01                            	mov    rsi,QWORD PTR [rip+0x1903581]        # 0x1426c4db8
   140dc1837:	48 3b de                                        	cmp    rbx,rsi
   140dc183a:	74 15                                           	je     0x140dc1851
   140dc183c:	48 8b fb                                        	mov    rdi,rbx
   140dc183f:	90                                              	nop
   140dc1840:	48 8b 0f                                        	mov    rcx,QWORD PTR [rdi]
   140dc1843:	e8 d8 02 00 00                                  	call   0x140dc1b20
   140dc1848:	48 83 c7 08                                     	add    rdi,0x8
   140dc184c:	48 3b fe                                        	cmp    rdi,rsi
   140dc184f:	75 ef                                           	jne    0x140dc1840
   140dc1851:	48 3b 1d 60 35 90 01                            	cmp    rbx,QWORD PTR [rip+0x1903560]        # 0x1426c4db8
   140dc1858:	74 07                                           	je     0x140dc1861
   140dc185a:	48 89 1d 57 35 90 01                            	mov    QWORD PTR [rip+0x1903557],rbx        # 0x1426c4db8
   140dc1861:	48 8b 1d 50 35 90 01                            	mov    rbx,QWORD PTR [rip+0x1903550]        # 0x1426c4db8
   140dc1868:	48 8b 35 41 35 90 01                            	mov    rsi,QWORD PTR [rip+0x1903541]        # 0x1426c4db0
   140dc186f:	48 3b f3                                        	cmp    rsi,rbx
   140dc1872:	74 6a                                           	je     0x140dc18de
   140dc1874:	48 8b 0e                                        	mov    rcx,QWORD PTR [rsi]
   140dc1877:	e8 74 a1 5a 00                                  	call   0x14136b9f0
   140dc187c:	84 c0                                           	test   al,al
   140dc187e:	75 09                                           	jne    0x140dc1889
   140dc1880:	48 83 c6 08                                     	add    rsi,0x8
   140dc1884:	48 3b f3                                        	cmp    rsi,rbx
   140dc1887:	75 eb                                           	jne    0x140dc1874
   140dc1889:	48 3b f3                                        	cmp    rsi,rbx
   140dc188c:	74 50                                           	je     0x140dc18de
   140dc188e:	48 8d 7e 08                                     	lea    rdi,[rsi+0x8]
   140dc1892:	48 3b fb                                        	cmp    rdi,rbx
   140dc1895:	74 24                                           	je     0x140dc18bb
   140dc1897:	48 8b 0f                                        	mov    rcx,QWORD PTR [rdi]
   140dc189a:	e8 51 a1 5a 00                                  	call   0x14136b9f0
   140dc189f:	84 c0                                           	test   al,al
   140dc18a1:	75 0a                                           	jne    0x140dc18ad
   140dc18a3:	48 8b 07                                        	mov    rax,QWORD PTR [rdi]
   140dc18a6:	48 89 06                                        	mov    QWORD PTR [rsi],rax
   140dc18a9:	48 83 c6 08                                     	add    rsi,0x8
   140dc18ad:	48 83 c7 08                                     	add    rdi,0x8
   140dc18b1:	48 3b fb                                        	cmp    rdi,rbx
   140dc18b4:	75 e1                                           	jne    0x140dc1897
   140dc18b6:	48 3b f3                                        	cmp    rsi,rbx
   140dc18b9:	74 23                                           	je     0x140dc18de
   140dc18bb:	48 8b 3d f6 34 90 01                            	mov    rdi,QWORD PTR [rip+0x19034f6]        # 0x1426c4db8
   140dc18c2:	48 2b fb                                        	sub    rdi,rbx
   140dc18c5:	4c 8b c7                                        	mov    r8,rdi
   140dc18c8:	48 8b d3                                        	mov    rdx,rbx
   140dc18cb:	48 8b ce                                        	mov    rcx,rsi
   140dc18ce:	e8 b7 74 79 00                                  	call   0x141558d8a
   140dc18d3:	48 8d 04 37                                     	lea    rax,[rdi+rsi*1]
   140dc18d7:	48 89 05 da 34 90 01                            	mov    QWORD PTR [rip+0x19034da],rax        # 0x1426c4db8
   140dc18de:	48 8b 1d d3 34 90 01                            	mov    rbx,QWORD PTR [rip+0x19034d3]        # 0x1426c4db8
   140dc18e5:	48 8b 35 c4 34 90 01                            	mov    rsi,QWORD PTR [rip+0x19034c4]        # 0x1426c4db0
   140dc18ec:	48 3b f3                                        	cmp    rsi,rbx
   140dc18ef:	74 6a                                           	je     0x140dc195b
   140dc18f1:	48 8b 0e                                        	mov    rcx,QWORD PTR [rsi]
   140dc18f4:	e8 97 f4 5a 00                                  	call   0x141370d90
   140dc18f9:	84 c0                                           	test   al,al
   140dc18fb:	75 09                                           	jne    0x140dc1906
   140dc18fd:	48 83 c6 08                                     	add    rsi,0x8
   140dc1901:	48 3b f3                                        	cmp    rsi,rbx
   140dc1904:	75 eb                                           	jne    0x140dc18f1
   140dc1906:	48 3b f3                                        	cmp    rsi,rbx
   140dc1909:	74 50                                           	je     0x140dc195b
   140dc190b:	48 8d 7e 08                                     	lea    rdi,[rsi+0x8]
   140dc190f:	48 3b fb                                        	cmp    rdi,rbx
   140dc1912:	74 24                                           	je     0x140dc1938
   140dc1914:	48 8b 0f                                        	mov    rcx,QWORD PTR [rdi]
   140dc1917:	e8 74 f4 5a 00                                  	call   0x141370d90
   140dc191c:	84 c0                                           	test   al,al
   140dc191e:	75 0a                                           	jne    0x140dc192a
   140dc1920:	48 8b 07                                        	mov    rax,QWORD PTR [rdi]
   140dc1923:	48 89 06                                        	mov    QWORD PTR [rsi],rax
   140dc1926:	48 83 c6 08                                     	add    rsi,0x8
   140dc192a:	48 83 c7 08                                     	add    rdi,0x8
   140dc192e:	48 3b fb                                        	cmp    rdi,rbx
   140dc1931:	75 e1                                           	jne    0x140dc1914
   140dc1933:	48 3b f3                                        	cmp    rsi,rbx
   140dc1936:	74 23                                           	je     0x140dc195b
   140dc1938:	48 8b 3d 79 34 90 01                            	mov    rdi,QWORD PTR [rip+0x1903479]        # 0x1426c4db8
   140dc193f:	48 2b fb                                        	sub    rdi,rbx
   140dc1942:	4c 8b c7                                        	mov    r8,rdi
   140dc1945:	48 8b d3                                        	mov    rdx,rbx
   140dc1948:	48 8b ce                                        	mov    rcx,rsi
   140dc194b:	e8 3a 74 79 00                                  	call   0x141558d8a
   140dc1950:	48 8d 04 37                                     	lea    rax,[rdi+rsi*1]
   140dc1954:	48 89 05 5d 34 90 01                            	mov    QWORD PTR [rip+0x190345d],rax        # 0x1426c4db8
   140dc195b:	48 8b 3d 56 34 90 01                            	mov    rdi,QWORD PTR [rip+0x1903456]        # 0x1426c4db8
   140dc1962:	48 8b 1d 47 34 90 01                            	mov    rbx,QWORD PTR [rip+0x1903447]        # 0x1426c4db0
   140dc1969:	48 3b df                                        	cmp    rbx,rdi
   140dc196c:	74 13                                           	je     0x140dc1981
   140dc196e:	66 90                                           	xchg   ax,ax
   140dc1970:	48 8b 0b                                        	mov    rcx,QWORD PTR [rbx]
   140dc1973:	e8 f8 ef 01 00                                  	call   0x140de0970
   140dc1978:	48 83 c3 08                                     	add    rbx,0x8
   140dc197c:	48 3b df                                        	cmp    rbx,rdi
   140dc197f:	75 ef                                           	jne    0x140dc1970

; Parallel batch, consume 0x680-byte slots, or serial traversal  [0x140dc19b9, 0x140dc1b1e)
   140dc19b9:	48 8b 15 f8 33 90 01                            	mov    rdx,QWORD PTR [rip+0x19033f8]        # 0x1426c4db8
   140dc19c0:	48 2b 15 e9 33 90 01                            	sub    rdx,QWORD PTR [rip+0x19033e9]        # 0x1426c4db0
   140dc19c7:	48 c1 fa 03                                     	sar    rdx,0x3
   140dc19cb:	48 8d 0d c6 33 90 01                            	lea    rcx,[rip+0x19033c6]        # 0x1426c4d98  ; fortress output slots begin
   140dc19d2:	e8 f9 86 02 00                                  	call   0x140dea0d0
   140dc19d7:	48 8b 05 ba 33 90 01                            	mov    rax,QWORD PTR [rip+0x19033ba]        # 0x1426c4d98  ; fortress output slots begin
   140dc19de:	48 89 44 24 20                                  	mov    QWORD PTR [rsp+0x20],rax
   140dc19e3:	4c 8b 0d ce 33 90 01                            	mov    r9,QWORD PTR [rip+0x19033ce]        # 0x1426c4db8
   140dc19ea:	4c 8b 05 bf 33 90 01                            	mov    r8,QWORD PTR [rip+0x19033bf]        # 0x1426c4db0
   140dc19f1:	48 8d 8d f0 05 00 00                            	lea    rcx,[rbp+0x5f0]
   140dc19f8:	e8 d3 8c 02 00                                  	call   0x140dea6d0
   140dc19fd:	48 8b 3d 9c 33 90 01                            	mov    rdi,QWORD PTR [rip+0x190339c]        # 0x1426c4da0  ; fortress output slots end
   140dc1a04:	48 8b 1d 8d 33 90 01                            	mov    rbx,QWORD PTR [rip+0x190338d]        # 0x1426c4d98  ; fortress output slots begin
   140dc1a0b:	48 3b df                                        	cmp    rbx,rdi
   140dc1a0e:	0f 84 f8 00 00 00                               	je     0x140dc1b0c
   140dc1a14:	48 8d 53 08                                     	lea    rdx,[rbx+0x8]
   140dc1a18:	48 8b 0b                                        	mov    rcx,QWORD PTR [rbx]
   140dc1a1b:	e8 90 0c 00 00                                  	call   0x140dc26b0
   140dc1a20:	48 81 c3 80 06 00 00                            	add    rbx,0x680
   140dc1a27:	48 3b df                                        	cmp    rbx,rdi
   140dc1a2a:	75 e8                                           	jne    0x140dc1a14
   140dc1a2c:	e9 db 00 00 00                                  	jmp    0x140dc1b0c
   140dc1a31:	48 8b 05 f8 c4 64 01                            	mov    rax,QWORD PTR [rip+0x164c4f8]        # 0x14240df30  ; world.units.active.end
   140dc1a38:	48 2b 05 e9 c4 64 01                            	sub    rax,QWORD PTR [rip+0x164c4e9]        # 0x14240df28  ; world.units.active.begin
   140dc1a3f:	48 c1 f8 03                                     	sar    rax,0x3
   140dc1a43:	83 e8 01                                        	sub    eax,0x1
   140dc1a46:	48 63 f8                                        	movsxd rdi,eax
   140dc1a49:	0f 88 bd 00 00 00                               	js     0x140dc1b0c
   140dc1a4f:	33 f6                                           	xor    esi,esi
   140dc1a51:	48 8b 05 d0 c4 64 01                            	mov    rax,QWORD PTR [rip+0x164c4d0]        # 0x14240df28  ; world.units.active.begin
   140dc1a58:	48 8b 1c f8                                     	mov    rbx,QWORD PTR [rax+rdi*8]
   140dc1a5c:	8b 83 10 01 00 00                               	mov    eax,DWORD PTR [rbx+0x110]
   140dc1a62:	a9 02 00 01 00                                  	test   eax,0x10002
   140dc1a67:	0f 85 95 00 00 00                               	jne    0x140dc1b02
   140dc1a6d:	f7 83 18 01 00 00 00 02 00 00                   	test   DWORD PTR [rbx+0x118],0x200
   140dc1a77:	0f 85 85 00 00 00                               	jne    0x140dc1b02
   140dc1a7d:	48 8b cb                                        	mov    rcx,rbx
   140dc1a80:	0f ba e0 19                                     	bt     eax,0x19
   140dc1a84:	73 07                                           	jae    0x140dc1a8d
   140dc1a86:	e8 05 f3 5a 00                                  	call   0x141370d90
   140dc1a8b:	eb 75                                           	jmp    0x140dc1b02
   140dc1a8d:	e8 8e 00 00 00                                  	call   0x140dc1b20
   140dc1a92:	84 c0                                           	test   al,al
   140dc1a94:	75 6c                                           	jne    0x140dc1b02
   140dc1a96:	48 8b cb                                        	mov    rcx,rbx
   140dc1a99:	e8 52 9f 5a 00                                  	call   0x14136b9f0
   140dc1a9e:	84 c0                                           	test   al,al
   140dc1aa0:	75 60                                           	jne    0x140dc1b02
   140dc1aa2:	48 8b cb                                        	mov    rcx,rbx
   140dc1aa5:	e8 e6 f2 5a 00                                  	call   0x141370d90
   140dc1aaa:	84 c0                                           	test   al,al
   140dc1aac:	75 54                                           	jne    0x140dc1b02
   140dc1aae:	48 8b cb                                        	mov    rcx,rbx
   140dc1ab1:	e8 ba ee 01 00                                  	call   0x140de0970
   140dc1ab6:	48 89 74 24 30                                  	mov    QWORD PTR [rsp+0x30],rsi
   140dc1abb:	89 74 24 3c                                     	mov    DWORD PTR [rsp+0x3c],esi
   140dc1abf:	0f 57 c0                                        	xorps  xmm0,xmm0
   140dc1ac2:	66 0f 7f 44 24 40                               	movdqa XMMWORD PTR [rsp+0x40],xmm0
   140dc1ac8:	89 b5 90 05 00 00                               	mov    DWORD PTR [rbp+0x590],esi
   140dc1ace:	c7 44 24 38 ff ff ff ff                         	mov    DWORD PTR [rsp+0x38],0xffffffff
   140dc1ad6:	48 89 b5 98 05 00 00                            	mov    QWORD PTR [rbp+0x598],rsi
   140dc1add:	48 c7 85 a0 05 00 00 ff ff ff ff                	mov    QWORD PTR [rbp+0x5a0],0xffffffffffffffff
   140dc1ae8:	48 8d 54 24 30                                  	lea    rdx,[rsp+0x30]
   140dc1aed:	48 8b cb                                        	mov    rcx,rbx
   140dc1af0:	e8 9b 0a 74 00                                  	call   0x141502590
   140dc1af5:	48 8d 54 24 30                                  	lea    rdx,[rsp+0x30]
   140dc1afa:	48 8b cb                                        	mov    rcx,rbx
   140dc1afd:	e8 ae 0b 00 00                                  	call   0x140dc26b0
   140dc1b02:	48 83 ef 01                                     	sub    rdi,0x1
   140dc1b06:	0f 89 45 ff ff ff                               	jns    0x140dc1a51
   140dc1b0c:	48 81 c4 b0 06 00 00                            	add    rsp,0x6b0
   140dc1b13:	41 5f                                           	pop    r15
   140dc1b15:	41 5e                                           	pop    r14
   140dc1b17:	41 5c                                           	pop    r12
   140dc1b19:	5f                                              	pop    rdi
   140dc1b1a:	5e                                              	pop    rsi
   140dc1b1b:	5b                                              	pop    rbx
   140dc1b1c:	5d                                              	pop    rbp
   140dc1b1d:	c3                                              	ret

; Build active unit context blocks of 200 pointers  [0x141416886, 0x14141695b)
   141416886:	48 8b 5f 18                                     	mov    rbx,QWORD PTR [rdi+0x18]
   14141688a:	4d 8b f4                                        	mov    r14,r12
   14141688d:	48 8b 7f 20                                     	mov    rdi,QWORD PTR [rdi+0x20]
   141416891:	48 89 6c 24 58                                  	mov    QWORD PTR [rsp+0x58],rbp
   141416896:	48 3b df                                        	cmp    rbx,rdi
   141416899:	0f 83 bc 00 00 00                               	jae    0x14141695b
   14141689f:	48 8b 2b                                        	mov    rbp,QWORD PTR [rbx]
   1414168a2:	f7 85 10 01 00 00 02 00 00 02                   	test   DWORD PTR [rbp+0x110],0x2000002
   1414168ac:	0f 85 a0 00 00 00                               	jne    0x141416952
   1414168b2:	f7 85 18 01 00 00 00 10 00 00                   	test   DWORD PTR [rbp+0x118],0x1000
   1414168bc:	0f 85 90 00 00 00                               	jne    0x141416952
   1414168c2:	48 85 c9                                        	test   rcx,rcx
   1414168c5:	74 0c                                           	je     0x1414168d3
   1414168c7:	81 b9 40 06 00 00 c8 00 00 00                   	cmp    DWORD PTR [rcx+0x640],0xc8
   1414168d1:	7c 6e                                           	jl     0x141416941
   1414168d3:	48 8b 16                                        	mov    rdx,QWORD PTR [rsi]
   1414168d6:	41 ff c7                                        	inc    r15d
   1414168d9:	48 8b 4e 08                                     	mov    rcx,QWORD PTR [rsi+0x8]
   1414168dd:	49 83 c6 08                                     	add    r14,0x8
   1414168e1:	48 2b ca                                        	sub    rcx,rdx
   1414168e4:	49 63 c7                                        	movsxd rax,r15d
   1414168e7:	48 c1 f9 03                                     	sar    rcx,0x3
   1414168eb:	48 3b c1                                        	cmp    rax,rcx
   1414168ee:	73 06                                           	jae    0x1414168f6
   1414168f0:	49 8b 0c 16                                     	mov    rcx,QWORD PTR [r14+rdx*1]
   1414168f4:	eb 44                                           	jmp    0x14141693a
   1414168f6:	b9 48 06 00 00                                  	mov    ecx,0x648
   1414168fb:	e8 00 0d 14 00                                  	call   0x141557600
   141416900:	48 89 44 24 50                                  	mov    QWORD PTR [rsp+0x50],rax
   141416905:	48 8b c8                                        	mov    rcx,rax
   141416908:	48 89 44 24 50                                  	mov    QWORD PTR [rsp+0x50],rax
   14141690d:	44 89 a0 40 06 00 00                            	mov    DWORD PTR [rax+0x640],r12d
   141416914:	48 8b 56 08                                     	mov    rdx,QWORD PTR [rsi+0x8]
   141416918:	48 3b 56 10                                     	cmp    rdx,QWORD PTR [rsi+0x10]
   14141691c:	74 0a                                           	je     0x141416928
   14141691e:	48 89 02                                        	mov    QWORD PTR [rdx],rax
   141416921:	48 83 46 08 08                                  	add    QWORD PTR [rsi+0x8],0x8
   141416926:	eb 12                                           	jmp    0x14141693a
   141416928:	4c 8d 44 24 50                                  	lea    r8,[rsp+0x50]
   14141692d:	48 8b ce                                        	mov    rcx,rsi
   141416930:	e8 5b b8 c5 fe                                  	call   0x140072190
   141416935:	48 8b 4c 24 50                                  	mov    rcx,QWORD PTR [rsp+0x50]
   14141693a:	44 89 a1 40 06 00 00                            	mov    DWORD PTR [rcx+0x640],r12d
   141416941:	48 63 81 40 06 00 00                            	movsxd rax,DWORD PTR [rcx+0x640]
   141416948:	48 89 2c c1                                     	mov    QWORD PTR [rcx+rax*8],rbp
   14141694c:	ff 81 40 06 00 00                               	inc    DWORD PTR [rcx+0x640]
   141416952:	48 83 c3 08                                     	add    rbx,0x8
   141416956:	e9 3b ff ff ff                                  	jmp    0x141416896
