/* Fortress unit preparation, perception and ordered decision calls | VA [0x140dc1390, 0x140dc1b1e) | Ghidra decompilation */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140dc1390(longlong *param_1)

{
  short sVar1;
  longlong lVar2;
  undefined8 *puVar3;
  longlong *plVar4;
  longlong *plVar5;
  char cVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  longlong lVar10;
  undefined8 *puVar11;
  undefined4 *puVar12;
  undefined4 *puVar13;
  ulonglong uVar14;
  longlong *plVar15;
  longlong *plVar16;
  longlong *plVar17;
  longlong *plVar18;
  ulonglong uVar19;
  longlong lVar20;
  int *piVar21;
  longlong unaff_GS_OFFSET;
  longlong *plStackX_8;
  short asStackX_10 [4];
  short asStackX_18 [8];
  undefined8 uStack_6b8;
  undefined4 uStack_6b0;
  undefined4 uStack_6ac;
  undefined8 uStack_6a8;
  undefined8 uStack_6a0;
  undefined4 uStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;

  iVar7 = (int)((longlong)_DAT_14240df30 - (longlong)_DAT_14240df28 >> 3) + -1;
  lVar20 = (longlong)iVar7;
  plStackX_8 = param_1;
  if (-1 < iVar7) {
    do {
      lVar2 = _DAT_14240df28[lVar20];
      if ((*(uint *)(lVar2 + 0x110) & 2) == 0) {
        if ((*(uint *)(lVar2 + 0x118) & 0x200) != 0) {
          plStackX_8 = (longlong *)CONCAT62(plStackX_8._2_6_,0x8ad0);
          if ((*(uint *)(lVar2 + 0x110) >> 0x19 & 1) == 0) {
            sVar1 = *(short *)(lVar2 + 0xa8);
            plStackX_8 = (longlong *)CONCAT62(plStackX_8._2_6_,sVar1);
            asStackX_10[0] = *(short *)(lVar2 + 0xaa);
            asStackX_18[0] = *(short *)(lVar2 + 0xac);
          }
          else {
            puVar3 = *(undefined8 **)(lVar2 + 0x1e0);
            for (puVar11 = *(undefined8 **)(lVar2 + 0x1d8); puVar11 < puVar3; puVar11 = puVar11 + 1)
            {
              iVar7 = (**(code **)(*(longlong *)*puVar11 + 0x10))();
              if ((iVar7 == 0xb) &&
                 (lVar10 = (**(code **)(*(longlong *)*puVar11 + 0x18))(), lVar10 != 0)) {
                FUN_140ca6c40(lVar10,&plStackX_8,asStackX_10,asStackX_18);
                break;
              }
            }
            sVar1 = (short)plStackX_8;
          }
          if (((((-1 < sVar1) && (sVar1 < _DAT_142510f3c)) && (-1 < asStackX_10[0])) &&
              ((asStackX_10[0] < _DAT_142510f40 && (-1 < asStackX_18[0])))) &&
             (asStackX_18[0] < _DAT_142510f44)) {
            if ((_DAT_142510f08 != 0) &&
               (lVar10 = *(longlong *)
                          (*(longlong *)
                            (*(longlong *)(_DAT_142510f08 + (longlong)(sVar1 >> 4) * 8) +
                            (longlong)(asStackX_10[0] >> 4) * 8) + (longlong)asStackX_18[0] * 8),
               lVar10 != 0)) {
              uVar8 = (int)sVar1 & 0x8000000f;
              if ((int)uVar8 < 0) {
                uVar8 = (uVar8 - 1 | 0xfffffff0) + 1;
              }
              uVar9 = (int)asStackX_10[0] & 0x8000000f;
              if ((int)uVar9 < 0) {
                uVar9 = (uVar9 - 1 | 0xfffffff0) + 1;
              }
              if ((*(uint *)(lVar10 + 0x2a0 +
                            ((longlong)(int)uVar8 * 0x10 + (longlong)(int)uVar9) * 4) & 0x200) != 0)
              goto LAB_140dc1632;
            }
          }
          *(uint *)(lVar2 + 0x118) = *(uint *)(lVar2 + 0x118) & 0xfffffdff;
          uVar8 = *(uint *)(lVar2 + 0x1288);
          if (uVar8 < 500) {
            puVar12 = (undefined4 *)((longlong)(int)uVar8 * 2000 + 0x1424183ac);
            puVar13 = (undefined4 *)((longlong)(int)uVar8 * 4 + 0x1424183ac);
            lVar10 = 500;
            do {
              *puVar13 = 0xffffffff;
              *puVar12 = 0xffffffff;
              puVar12 = puVar12 + 1;
              puVar13 = puVar13 + 500;
              lVar10 = lVar10 + -1;
            } while (lVar10 != 0);
          }
        }
        uVar8 = *(uint *)(lVar2 + 0x110);
        if ((uVar8 & 0x2010000) == 0) {
          if (*(int *)(lVar2 + 0x7f0) < 1) {
            uVar8 = uVar8 | 0x4000;
          }
          else {
            *(int *)(lVar2 + 0x7f0) = *(int *)(lVar2 + 0x7f0) + -1;
          }
          if (*(int *)(lVar2 + 0x7ec) < 1) {
            if (((*(short *)(lVar2 + 0x800) < 1) && (*(short *)(lVar2 + 0x804) < 10)) &&
               (*(int *)(lVar2 + 0x978) < 100)) {
              uVar8 = uVar8 | 1;
              *(uint *)(lVar2 + 0x110) = uVar8;
              if (*(int *)(lVar2 + 0x3d8) == -1) goto LAB_140dc1632;
            }
          }
          else {
            *(int *)(lVar2 + 0x7ec) = *(int *)(lVar2 + 0x7ec) + -1;
          }
          *(uint *)(lVar2 + 0x110) = uVar8 & 0xfffffffe;
        }
      }
LAB_140dc1632:
      lVar20 = lVar20 + -1;
    } while (-1 < lVar20);
  }
  FUN_141416830(0x14240df10);
  if ((_DAT_1423b9af0 < 3) || ((*(byte *)(_DAT_1423b9ae8 + 2) & 0x10) == 0)) {
    iVar7 = (int)((longlong)_DAT_14240df30 - (longlong)_DAT_14240df28 >> 3) + -1;
    lVar20 = (longlong)iVar7;
    if (iVar7 < 0) {
      return;
    }
    do {
      lVar2 = _DAT_14240df28[lVar20];
      if (((*(uint *)(lVar2 + 0x110) & 0x10002) == 0) && ((*(uint *)(lVar2 + 0x118) & 0x200) == 0))
      {
        if ((*(uint *)(lVar2 + 0x110) >> 0x19 & 1) == 0) {
          cVar6 = FUN_140dc1b20(lVar2);
          if (((cVar6 == '\0') && (cVar6 = FUN_14136b9f0(lVar2), cVar6 == '\0')) &&
             (cVar6 = FUN_141370d90(lVar2), cVar6 == '\0')) {
            FUN_140de0970(lVar2);
            uStack_6b8 = 0;
            uStack_6ac = 0;
            uStack_6a8 = 0;
            uStack_6a0 = 0;
            uStack_58 = 0;
            uStack_6b0 = 0xffffffff;
            uStack_50 = 0;
            uStack_48 = 0xffffffffffffffff;
            FUN_141502590(lVar2,&uStack_6b8);
            FUN_140dc26b0(lVar2,&uStack_6b8);
          }
        }
        else {
          FUN_141370d90();
        }
      }
      lVar20 = lVar20 + -1;
    } while (-1 < lVar20);
    return;
  }
  piVar21 = (int *)(**(longlong **)(unaff_GS_OFFSET + 0x58) + 0x130);
  if ((*piVar21 < _DAT_1426c4f10) && (FUN_141557efc(&DAT_1426c4f10), _DAT_1426c4f10 == -1)) {
    FUN_141557934(&UNK_141602e90);
    FUN_141557e90(&DAT_1426c4f10);
  }
  uVar19 = (longlong)_DAT_14240df30 - (longlong)_DAT_14240df28 >> 3;
  uVar14 = (longlong)_DAT_1426c4db8 - (longlong)_DAT_1426c4db0 >> 3;
  plVar18 = _DAT_14240df28;
  plVar17 = _DAT_14240df30;
  plVar15 = _DAT_1426c4db0;
  if (uVar19 < uVar14) {
    plVar16 = _DAT_1426c4db0 + uVar19;
    _DAT_1426c4db8 = _DAT_1426c4db0 + uVar19;
  }
  else {
    plVar16 = _DAT_1426c4db8;
    if (uVar14 < uVar19) {
      if ((ulonglong)(_DAT_1426c4dc0 - (longlong)_DAT_1426c4db0 >> 3) < uVar19) {
        FUN_1400720a0(&DAT_1426c4db0,uVar19);
        plVar18 = _DAT_14240df28;
        plVar17 = _DAT_14240df30;
        plVar15 = _DAT_1426c4db0;
        plVar16 = _DAT_1426c4db8;
      }
      else {
        plVar16 = _DAT_1426c4db8 + (uVar19 - uVar14);
        sub_141558a86(_DAT_1426c4db8,0);
        plVar18 = _DAT_14240df28;
        plVar17 = _DAT_14240df30;
        plVar15 = _DAT_1426c4db0;
        _DAT_1426c4db8 = plVar16;
      }
    }
  }
  for (; plVar5 = _DAT_1426c4db8, plVar4 = _DAT_14240df30, plVar18 != _DAT_14240df30;
      plVar18 = plVar18 + 1) {
    lVar20 = *plVar18;
    _DAT_14240df30 = plVar17;
    _DAT_1426c4db8 = plVar16;
    if (((*(uint *)(lVar20 + 0x110) & 0x10002) == 0) && ((*(uint *)(lVar20 + 0x118) & 0x200) == 0))
    {
      *plVar15 = lVar20;
      plVar15 = plVar15 + 1;
    }
    plVar17 = _DAT_14240df30;
    plVar16 = _DAT_1426c4db8;
    _DAT_1426c4db8 = plVar5;
    _DAT_14240df30 = plVar4;
  }
  _DAT_14240df30 = plVar17;
  if (plVar15 != _DAT_1426c4db8) {
    lVar20 = (longlong)plVar16 - (longlong)_DAT_1426c4db8;
    _DAT_1426c4db8 = plVar16;
    sub_141558d8a(plVar15,plVar5,lVar20);
    plVar16 = (longlong *)(lVar20 + (longlong)plVar15);
  }
  _DAT_1426c4db8 = plVar16;
  FUN_140dea230(&plStackX_8);
  plVar15 = plStackX_8;
  plVar17 = _DAT_1426c4db8;
  for (plVar18 = plStackX_8; plVar18 != plVar17; plVar18 = plVar18 + 1) {
    FUN_141370d90(*plVar18);
  }
  if (plVar15 != _DAT_1426c4db8) {
    _DAT_1426c4db8 = plVar15;
  }
  puVar11 = (undefined8 *)FUN_140dea480(&plStackX_8);
  plVar16 = _DAT_1426c4db8;
  plVar18 = (longlong *)*puVar11;
  plVar15 = _DAT_1426c4db0;
  for (plVar17 = plVar18; _DAT_1426c4db0 = plVar15, plVar17 != plVar16; plVar17 = plVar17 + 1) {
    FUN_140dc1b20(*plVar17);
    plVar15 = _DAT_1426c4db0;
  }
  if (plVar18 != _DAT_1426c4db8) {
    _DAT_1426c4db8 = plVar18;
  }
  plVar18 = _DAT_1426c4db8;
  if (plVar15 != _DAT_1426c4db8) {
    do {
      cVar6 = FUN_14136b9f0(*plVar15);
      if (cVar6 != '\0') break;
      plVar15 = plVar15 + 1;
    } while (plVar15 != plVar18);
    if (plVar15 != plVar18) {
      plVar17 = plVar15 + 1;
      if (plVar17 != plVar18) {
        do {
          cVar6 = FUN_14136b9f0(*plVar17);
          if (cVar6 == '\0') {
            *plVar15 = *plVar17;
            plVar15 = plVar15 + 1;
          }
          plVar17 = plVar17 + 1;
        } while (plVar17 != plVar18);
        if (plVar15 == plVar18) goto LAB_140dc18de;
      }
      lVar20 = (longlong)_DAT_1426c4db8 - (longlong)plVar18;
      sub_141558d8a(plVar15,plVar18,lVar20);
      _DAT_1426c4db8 = (longlong *)(lVar20 + (longlong)plVar15);
    }
  }
LAB_140dc18de:
  plVar15 = _DAT_1426c4db8;
  plVar16 = _DAT_1426c4db0;
  plVar17 = _DAT_1426c4db0;
  plVar18 = _DAT_1426c4db8;
  if (_DAT_1426c4db0 != _DAT_1426c4db8) {
    do {
      cVar6 = FUN_141370d90(*plVar16);
      if (cVar6 != '\0') break;
      plVar16 = plVar16 + 1;
    } while (plVar16 != plVar15);
    plVar17 = _DAT_1426c4db0;
    plVar18 = _DAT_1426c4db8;
    if (plVar16 != plVar15) {
      plVar18 = plVar16 + 1;
      if (plVar18 != plVar15) {
        do {
          cVar6 = FUN_141370d90(*plVar18);
          if (cVar6 == '\0') {
            *plVar16 = *plVar18;
            plVar16 = plVar16 + 1;
          }
          plVar18 = plVar18 + 1;
        } while (plVar18 != plVar15);
        plVar17 = _DAT_1426c4db0;
        plVar18 = _DAT_1426c4db8;
        if (plVar16 == plVar15) goto joined_r0x000140dc196c;
      }
      lVar20 = (longlong)_DAT_1426c4db8 - (longlong)plVar15;
      sub_141558d8a(plVar16,plVar15,lVar20);
      plVar18 = (longlong *)(lVar20 + (longlong)plVar16);
      plVar17 = _DAT_1426c4db0;
      _DAT_1426c4db8 = plVar18;
    }
  }
joined_r0x000140dc196c:
  for (; plVar15 = _DAT_1426c4db8, plVar17 != _DAT_1426c4db8; plVar17 = plVar17 + 1) {
    _DAT_1426c4db8 = plVar18;
    FUN_140de0970(*plVar17);
    plVar18 = _DAT_1426c4db8;
    _DAT_1426c4db8 = plVar15;
  }
  _DAT_1426c4db8 = plVar18;
  if ((*piVar21 < _DAT_1426c4f0c) && (FUN_141557efc(&DAT_1426c4f0c), _DAT_1426c4f0c == -1)) {
    FUN_141557934(FUN_141602e00);
    FUN_141557e90(&DAT_1426c4f0c);
  }
  FUN_140dea0d0(&DAT_1426c4d98,(longlong)_DAT_1426c4db8 - (longlong)_DAT_1426c4db0 >> 3);
  FUN_140dea6d0(&plStackX_8);
  puVar3 = _DAT_1426c4da0;
  for (puVar11 = _DAT_1426c4d98; puVar11 != puVar3; puVar11 = puVar11 + 0xd0) {
    FUN_140dc26b0(*puVar11,puVar11 + 1);
  }
  return;
}

/* Unit context block construction | VA [0x141416830, 0x141416972) | Ghidra decompilation */

void FUN_141416830(longlong param_1)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong lVar3;
  ulonglong *puVar4;
  longlong *plVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  uint uVar8;
  ulonglong uStackX_8;
  ulonglong uVar9;

  plVar1 = (longlong *)(param_1 + 0x80);
  uVar7 = 0;
  plVar2 = *(longlong **)(param_1 + 0x88);
  for (plVar5 = (longlong *)*plVar1; plVar5 < plVar2; plVar5 = plVar5 + 1) {
    *(undefined4 *)(*plVar5 + 0x640) = 0;
  }
  uVar6 = uVar7;
  if (*(longlong *)(param_1 + 0x88) - *plVar1 >> 3 != 0) {
    uVar6 = *(ulonglong *)*plVar1;
  }
  plVar2 = *(longlong **)(param_1 + 0x20);
  uVar9 = uVar7;
  for (plVar5 = *(longlong **)(param_1 + 0x18); plVar5 < plVar2; plVar5 = plVar5 + 1) {
    lVar3 = *plVar5;
    if (((*(uint *)(lVar3 + 0x110) & 0x2000002) == 0) && ((*(uint *)(lVar3 + 0x118) & 0x1000) == 0))
    {
      if ((uVar6 == 0) || (199 < *(int *)(uVar6 + 0x640))) {
        uVar8 = (int)uVar9 + 1;
        uVar9 = (ulonglong)uVar8;
        uVar7 = uVar7 + 8;
        if ((ulonglong)(longlong)(int)uVar8 <
            (ulonglong)(*(longlong *)(param_1 + 0x88) - *plVar1 >> 3)) {
          uVar6 = *(ulonglong *)(uVar7 + *plVar1);
        }
        else {
          uStackX_8 = FUN_141557600(0x648);
          *(undefined4 *)(uStackX_8 + 0x640) = 0;
          puVar4 = *(ulonglong **)(param_1 + 0x88);
          if (puVar4 == *(ulonglong **)(param_1 + 0x90)) {
            FUN_140072190(plVar1,puVar4,&uStackX_8);
            uVar6 = uStackX_8;
          }
          else {
            *puVar4 = uStackX_8;
            *(longlong *)(param_1 + 0x88) = *(longlong *)(param_1 + 0x88) + 8;
            uVar6 = uStackX_8;
          }
        }
        *(undefined4 *)(uVar6 + 0x640) = 0;
      }
      *(longlong *)(uVar6 + (longlong)*(int *)(uVar6 + 0x640) * 8) = lVar3;
      *(int *)(uVar6 + 0x640) = *(int *)(uVar6 + 0x640) + 1;
    }
  }
  return;
}
