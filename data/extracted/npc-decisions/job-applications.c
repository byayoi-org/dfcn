/* Initialize three candidate slots per worker | parent VA [0x140d28670, 0x140d30e87) | Ghidra excerpt (parent range) */

/* WARNING: Removing unreachable block (ram,0x000140d2fc6d) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140d28670(undefined8 param_1)
/* ... */
*(uint *)(lVar53 + 0x110) = *(uint *)(lVar53 + 0x110) & 0xffffefff;
alStack_fd8[lVar56] = lVar53;
piVar33[0] = -1;
piVar33[1] = -1;
piVar36[0] = 0;
piVar36[1] = 0;
piVar33[2] = -1;
piVar36[2] = 0;
piVar33 = piVar33 + 3;
piVar36 = piVar36 + 3;
iVar52 = iVar52 + 1;
lVar56 = lVar56 + 1;
if (499 < lVar56) break;
/* ... */

/* Reset shared heap and eligible posting counts | parent VA [0x140d28670, 0x140d30e87) | Ghidra excerpt (parent range) */

/* WARNING: Removing unreachable block (ram,0x000140d2fc6d) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140d28670(undefined8 param_1)
/* ... */
if (iVar52 != 0) {
  lVar56 = *(longlong *)(&stack0x00000050 + lVar26);
  *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28a4b;
  sub_140d1d040(lVar56 + 0x14cf8);
  *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28a5b;
  sub_140070800(lVar56 + 0x14ce0,&uStack_40f0);
  *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28a6e;
  sub_1400707f0(lVar56 + 0x14ce0,auStack_40d0);
  *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28a82;
  puVar27 = (undefined1 *)sub_1400703e0(&uStack_40f0,asStack_41d8,auStack_40d0);
  uVar1 = *puVar27;
  *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28a8c;
  cVar11 = sub_140066d70(uVar1,0);
  while (cVar11 != '\0') {
    *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28a99;
    plVar28 = (longlong *)sub_1400703d0(&uStack_40f0);
    lVar53 = *plVar28;
    if ((((*(byte *)(lVar53 + 0x10) & 1) == 0) && (*(longlong *)(lVar53 + 8) != 0)) &&
       ((*(byte *)(*(longlong *)(lVar53 + 8) + 0x2c) & 2) == 0)) {
      *(undefined4 *)(lVar53 + 0x14) = 0;
    }
    *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28ac1;
    sub_1400703c0(&uStack_40f0);
    *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28ad5;
    puVar27 = (undefined1 *)sub_1400703e0(&uStack_40f0,asStack_41d8,auStack_40d0);
    uVar1 = *puVar27;
    *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28adf;
    cVar11 = sub_140066d70(uVar1,0);
  }
/* ... */

/* GatherPlants eligibility and ranking; update rough application count | parent VA [0x140d28670, 0x140d30e87) | Ghidra excerpt (parent range) */

/* WARNING: Removing unreachable block (ram,0x000140d2fc6d) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140d28670(undefined8 param_1)
/* ... */
        case 0xc:
          sVar13 = *(short *)(lVar29 + 0x1c);
          sVar16 = *(short *)(lVar29 + 0x1e);
          sVar14 = *(short *)(lVar29 + 0x20);
          uVar24 = (uint)sVar14;
          *(short *)(&stack0x0000003c + lVar26) = sVar14;
          *(undefined4 *)(&stack0x00000040 + lVar26) = 3;
          *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28bdf;
          lVar53 = func_0x0001414eec50(0x1423fa350,sVar13,sVar16,sVar14);
          if (lVar53 != 0) {
            uVar43 = (int)*(short *)(lVar29 + 0x1c) & 0x8000000f;
            if ((int)uVar43 < 0) {
              uVar43 = (uVar43 - 1 | 0xfffffff0) + 1;
            }
            uVar22 = (int)*(short *)(lVar29 + 0x1e) & 0x8000000f;
            if ((int)uVar22 < 0) {
              uVar22 = (uVar22 - 1 | 0xfffffff0) + 1;
            }
            *(int *)(&stack0x00000040 + lVar26) =
                 7 - *(int *)(lVar53 + 8 +
                             ((longlong)(int)uVar43 * 0x10 + (longlong)(int)uVar22) * 4) / 1000;
          }
          cStack_4048 = '\0';
          uStack_3ed4 = uStack_3ed4 & 0xff;
          *(undefined4 *)(&stack0x00000000 + lVar26) = 0;
          (&stack0xfffffffffffffff8)[lVar26] = 0;
          *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28c68;
          cVar11 = FUN_1414cb630(lVar56,sVar13,sVar16);
          if (cVar11 != '\0') {
            cStack_4048 = '\x01';
            *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28c8b;
            uVar23 = FUN_14010c740(lVar56,sVar13,sVar16);
            *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28ca1;
            uVar45 = func_0x00014013d380(&iStack_4044,(longlong)(char)uStack_3ed4._1_1_);
            *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28cab;
            puVar32 = (undefined4 *)sub_140070810(uVar45,0);
            *puVar32 = uVar23;
            *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28cc1;
            uVar45 = func_0x00014013d380(&iStack_4044,(longlong)(char)uStack_3ed4._1_1_);
            *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28cce;
            piVar33 = (int *)sub_140070810(uVar45,1);
            *piVar33 = (int)sVar13;
            *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28ce5;
            uVar45 = func_0x00014013d380(&iStack_4044,(longlong)(char)uStack_3ed4._1_1_);
            *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28cf2;
            piVar33 = (int *)sub_140070810(uVar45,2);
            *piVar33 = (int)sVar16;
            *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28d09;
            uVar45 = func_0x00014013d380(&iStack_4044,(longlong)(char)uStack_3ed4._1_1_);
            *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28d16;
            puVar34 = (uint *)sub_140070810(uVar45,3);
            *puVar34 = uVar24;
            uStack_3ed4 = CONCAT11(uStack_3ed4._1_1_ + '\x01',(byte)uStack_3ed4);
          }
          if (cStack_4048 == '\0') goto LAB_140d28f5f;
          lVar56 = 0;
          lVar53 = *(longlong *)(&stack0x00000048 + lVar26);
          if (0 < lVar53) {
            lVar29 = 0;
            do {
              lVar51 = alStack_fd8[lVar56];
              if (((*(longlong *)(lVar51 + 0x4d8) == 0) ||
                  ((*(uint *)(lStack_41b0 + 0x2c) & 0x40000) != 0)) &&
                 (*(char *)(lVar51 + 0xae0) != '\0')) {
                (&stack0xfffffffffffffff8)[lVar26] = 1;
                *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28d89;
                cVar11 = FUN_1413c0cb0(lVar51,sVar13,sVar16);
                if (cVar11 != '\0') {
                  cVar12 = '\0';
                  cVar11 = (char)(uStack_3ed4 >> 8);
                  uStack_3ed4 = uStack_3ed4 & 0xff00;
                  if ('\0' < cVar11) {
                    do {
                      *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28dc0;
                      uVar45 = func_0x00014013d380(&iStack_4044,(longlong)cVar12);
                      uVar15 = *(undefined2 *)(lVar51 + 0xaa);
                      uVar18 = *(undefined2 *)(lVar51 + 0xa8);
                      *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28de4;
                      iVar52 = FUN_14010c740(*(undefined8 *)(&stack0x00000050 + lVar26),uVar18,
                                             uVar15);
                      *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28df0;
                      piVar33 = (int *)sub_140070810(uVar45,0);
                      cVar11 = uStack_3ed4._1_1_;
                      cVar12 = (byte)uStack_3ed4;
                      if (*piVar33 == iVar52) break;
                      cVar12 = (byte)uStack_3ed4 + '\x01';
                      uStack_3ed4 = CONCAT11(uStack_3ed4._1_1_,cVar12);
                    } while (cVar12 < (char)uStack_3ed4._1_1_);
                    lVar53 = *(longlong *)(&stack0x00000048 + lVar26);
                    uVar24 = (uint)*(ushort *)(&stack0x0000003c + lVar26);
                  }
                  if (cVar12 != cVar11) {
                    sVar14 = *(short *)(lVar51 + 0xac);
                    sVar2 = *(short *)(lVar51 + 0xaa);
                    sVar19 = *(short *)(lVar51 + 0xa8);
                    *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28e47;
                    sVar14 = FUN_140a01b40(sVar19 - sVar13,sVar2 - sVar16,sVar14 - (short)uVar24);
                    iVar52 = piStack_4110[5];
                    iVar44 = (1000 - iVar52) * 10 - (int)sVar14;
                    iVar21 = iVar44 + 20000000;
                    if ((*(uint *)(lStack_41b0 + 0x2c) & 0x40000) == 0) {
                      iVar21 = iVar44;
                    }
                    if (-1 < iVar21) {
                      iVar21 = *(int *)(&stack0x00000040 + lVar26) * 1000 + iVar21;
                      iVar44 = iVar21 + 0x14;
                      if (*(short *)(lVar51 + 0xa0) != 0x67) {
                        iVar44 = iVar21;
                      }
                      iVar21 = *(int *)((longlong)aiStack_3eb8 + lVar29 + 4);
                      if (*(int *)((longlong)aiStack_3eb8 + lVar29) < iVar44) {
                        *(undefined4 *)((longlong)aiStack_2748 + lVar29 + 8) =
                             *(undefined4 *)((longlong)aiStack_2748 + lVar29 + 4);
                        *(int *)((longlong)aiStack_3eb8 + lVar29 + 8) = iVar21;
                        *(undefined4 *)((longlong)aiStack_2748 + lVar29 + 4) =
                             *(undefined4 *)((longlong)aiStack_2748 + lVar29);
                        *(undefined4 *)((longlong)aiStack_3eb8 + lVar29 + 4) =
                             *(undefined4 *)((longlong)aiStack_3eb8 + lVar29);
                        *(int *)((longlong)aiStack_2748 + lVar29) = *piStack_4110;
                        *(int *)((longlong)aiStack_3eb8 + lVar29) = iVar44;
                      }
                      else if (iVar21 < iVar44) {
                        *(undefined4 *)((longlong)aiStack_2748 + lVar29 + 8) =
                             *(undefined4 *)((longlong)aiStack_2748 + lVar29 + 4);
                        *(int *)((longlong)aiStack_3eb8 + lVar29 + 8) = iVar21;
                        *(int *)((longlong)aiStack_2748 + lVar29 + 4) = *piStack_4110;
                        *(int *)((longlong)aiStack_3eb8 + lVar29 + 4) = iVar44;
                      }
                      else {
                        if (iVar44 <= *(int *)((longlong)aiStack_3eb8 + lVar29 + 8))
                        goto code_r0x000140d28f4a;
                        *(int *)((longlong)aiStack_2748 + lVar29 + 8) = *piStack_4110;
                        *(int *)((longlong)aiStack_3eb8 + lVar29 + 8) = iVar44;
                      }
                      piStack_4110[5] = iVar52 + 1;
                    }
                  }
                }
              }
code_r0x000140d28f4a:
              lVar56 = lVar56 + 1;
              lVar29 = lVar29 + 0xc;
            } while (lVar56 < lVar53);
            goto LAB_140d28f5a;
          }
/* ... */

/* Submit candidates and consume the top application | parent VA [0x140d28670, 0x140d30e87) | Ghidra excerpt (parent range) */

/* WARNING: Removing unreachable block (ram,0x000140d2fc6d) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140d28670(undefined8 param_1)
/* ... */
if (0 < lVar53) {
  lVar51 = 0;
  lVar29 = 0;
  do {
    lVar50 = alStack_fd8[lVar51];
    if (*(int *)((longlong)aiStack_2748 + lVar29) != -1) {
      *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d28fdd;
      sub_140d1d050(0x14240f048,lVar50);
    }
    if (*(int *)((longlong)aiStack_2748 + lVar29 + 4) != -1) {
      *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d29002;
      sub_140d1d050(0x14240f048,lVar50);
    }
    if (*(int *)((longlong)aiStack_2748 + lVar29 + 8) != -1) {
      *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d29027;
      sub_140d1d050(0x14240f048,lVar50);
    }
    lVar51 = lVar51 + 1;
    lVar29 = lVar29 + 0xc;
  } while (lVar51 < lVar53);
}
if (0 < *(int *)(lVar56 + 0x1c9f8)) {
  lStack_40c8 = lVar56 + 0x14ce0;
  plVar28 = (longlong *)(lVar56 + 0x14cf8);
  *(short *)(&stack0x0000003a + lVar26) = (short)iStack_41a0;
  uStack_41b8 = (short)iStack_41a0;
  uVar15 = (short)iStack_41a0;
  plStack_4100 = plVar28;
  do {
    if ((*plVar28 == 0) || ((*(uint *)(*plVar28 + 0x110) & 0x1000) != 0)) goto LAB_140d305e7;
    lVar53 = plVar28[1];
    *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d29097;
    plVar31 = (longlong *)sub_1400707e0(lStack_40c8,(longlong)(int)lVar53);
    lStack_40c0 = *plVar31;
    piVar33 = *(int **)(lStack_40c0 + 8);
    piStack_41d0 = piVar33;
    if (piVar33 == (int *)0x0) goto LAB_140d305d4;
    iVar52 = -1;
    piVar33[4] = -1;
    if ((*(byte *)(lStack_40c0 + 0x10) & 1) != 0) goto LAB_140d305d4;
    sVar13 = (short)piVar33[5];
    switch(sVar13) {
/* ... */

/* GatherPlants worker assignment and destination | parent VA [0x140d28670, 0x140d30e87) | Ghidra excerpt (parent range) */

/* WARNING: Removing unreachable block (ram,0x000140d2fc6d) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140d28670(undefined8 param_1)
/* ... */
case 0xc:
  sVar13 = (short)piVar33[7];
  sVar16 = *(short *)((longlong)piVar33 + 0x1e);
  sVar14 = (short)piVar33[8];
  cStack_4048 = '\0';
  uStack_3ed4 = uStack_3ed4 & 0xff;
  *(undefined4 *)(&stack0x00000000 + lVar26) = 0;
  (&stack0xfffffffffffffff8)[lVar26] = 0;
  *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d647;
  cVar11 = FUN_1414cb630(lVar56,sVar13,sVar16,sVar14);
  if (cVar11 != '\0') {
    cStack_4048 = '\x01';
    *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d669;
    uVar23 = FUN_14010c740(lVar56,sVar13,sVar16,sVar14);
    *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d67f;
    uVar45 = func_0x00014013d380(&iStack_4044,(longlong)(char)uStack_3ed4._1_1_);
    *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d689;
    puVar32 = (undefined4 *)sub_140070810(uVar45,0);
    *puVar32 = uVar23;
    *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d69f;
    uVar45 = func_0x00014013d380(&iStack_4044,(longlong)(char)uStack_3ed4._1_1_);
    *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d6ac;
    piVar36 = (int *)sub_140070810(uVar45,1);
    *piVar36 = (int)sVar13;
    *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d6c2;
    uVar45 = func_0x00014013d380(&iStack_4044,(longlong)(char)uStack_3ed4._1_1_);
    *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d6cf;
    piVar36 = (int *)sub_140070810(uVar45,2);
    *piVar36 = (int)sVar16;
    *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d6e5;
    uVar45 = func_0x00014013d380(&iStack_4044,(longlong)(char)uStack_3ed4._1_1_);
    *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d6f2;
    piVar36 = (int *)sub_140070810(uVar45,3);
    *piVar36 = (int)sVar14;
    uStack_3ed4 = CONCAT11(uStack_3ed4._1_1_ + '\x01',(byte)uStack_3ed4);
  }
  lVar53 = *plVar28;
  *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d704;
  FUN_140a5d490(lVar53);
  *(undefined8 *)(&stack0xfffffffffffffff8 + lVar26) = 0;
  lVar53 = *plVar28;
  *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d71e;
  FUN_1413415a0(lVar53,0,0,1);
  lVar53 = *plVar28;
  *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d72a;
  FUN_141344970(lVar53,piVar33);
  *(uint *)(*plVar28 + 0x110) = *(uint *)(*plVar28 + 0x110) | 0x1000;
  lVar53 = *plVar28;
  *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d741;
  sub_140075020(lVar53);
  sVar13 = -1;
  cVar11 = '\0';
  uVar17 = uStack_3ed4 >> 8;
  uStack_3ed4 = uStack_3ed4 & 0xff00;
  if ('\0' < (char)uVar17) {
    do {
      *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d770;
      uVar45 = func_0x00014013d380(&iStack_4044,(longlong)cVar11);
      lVar53 = *plVar28;
      uVar15 = *(undefined2 *)(lVar53 + 0xac);
      uVar18 = *(undefined2 *)(lVar53 + 0xaa);
      uVar20 = *(undefined2 *)(lVar53 + 0xa8);
      *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d796;
      iVar52 = FUN_14010c740(lVar56,uVar20,uVar18,uVar15);
      *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d7a2;
      piVar33 = (int *)sub_140070810(uVar45,0);
      if (*piVar33 == iVar52) {
        *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d7be;
        uVar45 = func_0x00014013d380(&iStack_4044,(longlong)(char)(byte)uStack_3ed4);
        *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d7cb;
        psVar39 = (short *)sub_140070810(uVar45,1);
        sVar16 = *psVar39;
        *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d7e2;
        uVar45 = func_0x00014013d380(&iStack_4044,(longlong)(char)(byte)uStack_3ed4);
        *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d7ef;
        psVar39 = (short *)sub_140070810(uVar45,2);
        sVar14 = *psVar39;
        *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d806;
        uVar45 = func_0x00014013d380(&iStack_4044,(longlong)(char)(byte)uStack_3ed4);
        *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d813;
        psVar39 = (short *)sub_140070810(uVar45,3);
        sVar2 = *psVar39;
        lVar53 = *plVar28;
        sVar19 = *(short *)(lVar53 + 0xac);
        sVar4 = *(short *)(lVar53 + 0xaa);
        sVar5 = *(short *)(lVar53 + 0xa8);
        *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d840;
        sVar19 = FUN_140a01b40(sVar16 - sVar5,sVar14 - sVar4,sVar2 - sVar19);
        if ((sVar19 < sVar13) || (sVar13 == -1)) {
          sVar13 = sVar19;
          asStack_4154[0] = sVar16;
          asStack_4150[0] = sVar14;
          asStack_414c[0] = sVar2;
        }
      }
      cVar11 = (byte)uStack_3ed4 + '\x01';
      uStack_3ed4 = CONCAT11(uStack_3ed4._1_1_,cVar11);
    } while (cVar11 < (char)uStack_3ed4._1_1_);
  }
  *(undefined4 *)(&stack0xfffffffffffffff8 + lVar26) = 0x93;
  lVar53 = *plVar28;
  *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d2d895;
  FUN_140074e30(lVar53,asStack_4154[0]);
  break;
/* ... */

/* Posting invalidation and heap removal | parent VA [0x140d28670, 0x140d30e87) | Ghidra excerpt (parent range) */

/* WARNING: Removing unreachable block (ram,0x000140d2fc6d) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140d28670(undefined8 param_1)
/* ... */
LAB_140d305d4:
          *(uint *)(lStack_40c0 + 0x10) = *(uint *)(lStack_40c0 + 0x10) | 1;
          *(undefined8 *)(lStack_40c0 + 8) = 0;
LAB_140d305e7:
          *(undefined8 *)((longlong)&uStack_30 + lVar26) = 0x140d305f1;
          FUN_140d1d0c0(plVar28,0);
        } while (0 < *(int *)(lVar56 + 0x1c9f8));
/* ... */

/* Horizontal distance plus vertical difference | VA [0x140a01b40, 0x140a01b8c) | Ghidra decompilation */

undefined4 FUN_140a01b40(short param_1,short param_2,short param_3)

{
  short sVar1;
  float fVar2;

  fVar2 = (float)((int)param_2 * (int)param_2 + (int)param_1 * (int)param_1);
  if (fVar2 < 0.0) {
    fVar2 = (float)sub_141558df6(fVar2);
  }
  else {
    fVar2 = SQRT(fVar2);
  }
  sVar1 = (short)-(int)param_3;
  if (-(int)param_3 < 0) {
    sVar1 = param_3;
  }
  return CONCAT22((short)((uint)(int)fVar2 >> 0x10),(short)(int)fVar2 + sVar1);
}

/* Application heap insertion | VA [0x140d1d050, 0x140d1d0bd) | Ghidra decompilation */

void sub_140d1d050(longlong param_1,undefined8 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  int iVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  ulonglong uVar7;
  ulonglong uVar8;

  iVar3 = *(int *)(param_1 + 32000);
  uVar7 = (ulonglong)iVar3;
  if (iVar3 < 2000) {
    *(undefined8 *)(param_1 + uVar7 * 0x10) = param_2;
    *(undefined4 *)(param_1 + 8 + uVar7 * 0x10) = param_3;
    *(undefined4 *)(param_1 + 0xc + uVar7 * 0x10) = param_4;
    *(int *)(param_1 + 32000) = *(int *)(param_1 + 32000) + 1;
    if (0 < iVar3) {
      do {
        uVar8 = uVar7 & 0xffffffff;
        if (*(int *)(param_1 + 0xc + uVar8 * 0x10) <=
            *(int *)(param_1 + 0xc + (uVar7 & 0xfffffffe) * 8)) {
          return;
        }
        puVar1 = (undefined8 *)(param_1 + uVar8 * 0x10);
        uVar4 = puVar1[1];
        uVar7 = uVar7 >> 1 & 0x7fffffff;
        puVar2 = (undefined8 *)(param_1 + uVar7 * 0x10);
        uVar5 = *puVar2;
        uVar6 = puVar2[1];
        puVar2 = (undefined8 *)(param_1 + uVar7 * 0x10);
        *puVar2 = *puVar1;
        puVar2[1] = uVar4;
        puVar1 = (undefined8 *)(param_1 + uVar8 * 0x10);
        *puVar1 = uVar5;
        puVar1[1] = uVar6;
      } while ((int)uVar7 != 0);
    }
  }
  return;
}

/* Application heap removal | VA [0x140d1d0c0, 0x140d1d180) | Ghidra decompilation */

void FUN_140d1d0c0(undefined8 *param_1)

{
  int iVar1;
  undefined8 uVar2;
  int iVar3;
  longlong lVar4;
  undefined8 *puVar5;
  int iVar6;
  undefined8 *puVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  undefined4 uVar15;

  iVar3 = 0;
  iVar1 = *(int *)(param_1 + 4000);
  if (0 < iVar1) {
    iVar6 = iVar1 + -1;
    *(int *)(param_1 + 4000) = iVar6;
    uVar2 = (param_1 + (longlong)iVar1 * 2 + -2)[1];
    *param_1 = param_1[(longlong)iVar1 * 2 + -2];
    param_1[1] = uVar2;
    if (0 < iVar6) {
      do {
        iVar1 = iVar3 * 2;
        lVar4 = (longlong)iVar3;
        iVar3 = iVar1 + 1;
        puVar5 = param_1 + lVar4 * 2;
        puVar7 = param_1 + (longlong)iVar1 * 2;
        if (*(int *)((longlong)puVar5 + 0xc) < *(int *)((longlong)puVar7 + 0xc)) {
          uVar8 = *(undefined4 *)puVar5;
          uVar9 = *(undefined4 *)((longlong)puVar5 + 4);
          uVar10 = *(undefined4 *)(puVar5 + 1);
          uVar11 = *(undefined4 *)((longlong)puVar5 + 0xc);
          if ((iVar3 < iVar6) &&
             (lVar4 = (longlong)iVar1 + 1,
             *(int *)((longlong)puVar7 + 0xc) < *(int *)((longlong)param_1 + lVar4 * 0x10 + 0xc)))
          goto LAB_140d1d15b;
          uVar12 = *(undefined4 *)puVar7;
          uVar13 = *(undefined4 *)((longlong)puVar7 + 4);
          uVar14 = *(undefined4 *)(puVar7 + 1);
          uVar15 = *(undefined4 *)((longlong)puVar7 + 0xc);
          *(undefined4 *)puVar7 = uVar8;
          *(undefined4 *)((longlong)puVar7 + 4) = uVar9;
          *(undefined4 *)(puVar7 + 1) = uVar10;
          *(undefined4 *)((longlong)puVar7 + 0xc) = uVar11;
          iVar3 = iVar1;
        }
        else {
          if (iVar6 <= iVar3) {
            return;
          }
          uVar8 = *(undefined4 *)puVar5;
          uVar9 = *(undefined4 *)((longlong)puVar5 + 4);
          uVar10 = *(undefined4 *)(puVar5 + 1);
          uVar11 = *(undefined4 *)((longlong)puVar5 + 0xc);
          lVar4 = (longlong)iVar1 + 1;
LAB_140d1d15b:
          puVar7 = param_1 + lVar4 * 2;
          uVar12 = *(undefined4 *)puVar7;
          uVar13 = *(undefined4 *)((longlong)puVar7 + 4);
          uVar14 = *(undefined4 *)(puVar7 + 1);
          uVar15 = *(undefined4 *)((longlong)puVar7 + 0xc);
          puVar7 = param_1 + lVar4 * 2;
          *(undefined4 *)puVar7 = uVar8;
          *(undefined4 *)((longlong)puVar7 + 4) = uVar9;
          *(undefined4 *)(puVar7 + 1) = uVar10;
          *(undefined4 *)((longlong)puVar7 + 0xc) = uVar11;
        }
        *(undefined4 *)puVar5 = uVar12;
        *(undefined4 *)((longlong)puVar5 + 4) = uVar13;
        *(undefined4 *)(puVar5 + 1) = uVar14;
        *(undefined4 *)((longlong)puVar5 + 0xc) = uVar15;
        iVar6 = *(int *)(param_1 + 4000);
      } while (iVar3 * 2 < iVar6);
    }
  }
  return;
}

/* Worker reference and current_job assignment | parent VA [0x141344970, 0x141344ecd) | Ghidra excerpt (parent range) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141344970(longlong param_1,longlong param_2)
/* ... */
FUN_140d248f0(param_2,0x13,*(undefined4 *)(param_1 + 0x130));
*(longlong *)(param_1 + 0x4d8) = param_2;
*(undefined2 *)(param_2 + 0x74) = 0;
/* ... */
