/* Fortress tick and periodic job assignment | parent VA [0x1408cf2e0, 0x1408d5330) | Ghidra excerpt (parent range) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1408cf2e0(longlong *param_1)
/* ... */
_DAT_1423b0d58 = (_DAT_1423b0d58 + 1) % 0x62700;
if (_DAT_1418c4234 == 4) {
  lVar22 = 0;
  if (_DAT_1423b0d58 == (_DAT_1423b0d58 / 10) * 10) {
    lVar11 = 0x13;
    do {
      puVar23 = (undefined4 *)sub_140070810(0x1426beaf0,lVar22 + 1);
      uVar8 = *puVar23;
      puVar23 = (undefined4 *)sub_140070810(0x1426beaf0,lVar22);
      *puVar23 = uVar8;
      lVar22 = lVar22 + 1;
      lVar11 = lVar11 + -1;
    } while (lVar11 != 0);
    puVar23 = (undefined4 *)sub_140070810(0x1426beaf0,0x13);
    *puVar23 = 0;
    FUN_141467550(0x1423fa350,0);
  }
}
else {
  if (_DAT_1423b0d58 == (_DAT_1423b0d58 / 100) * 100) {
    FUN_140ab1680();
  }
  do {
    FUN_14152e1c0(0x1423fa350);
    lVar22 = lVar22 + -1;
  } while (lVar22 != 0);
  if (_DAT_1423b0d58 % 100 == 0) {
    _DAT_1418d54e8 = 0x101;
  }
  else if (_DAT_1423b0d58 % 100 == 0x23) {
    FUN_140d28670(0x1423fa350);
  }
/* ... */

/* Fortress unit batch call | parent VA [0x1408cf2e0, 0x1408d5330) | Ghidra excerpt (parent range) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1408cf2e0(longlong *param_1)
/* ... */
FUN_140ecfa80();
FUN_1400ada30(0x1423fa350);
FUN_140dc1390(0x1423fa350);
/* ... */

/* Adventure unit batch | VA [0x141501f70, 0x14150251c) | Ghidra decompilation */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141501f70(longlong *param_1)

{
  longlong lVar1;
  code *pcVar2;
  double dVar3;
  double dVar4;
  longlong *plVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  undefined8 *puVar9;
  undefined8 *puVar10;
  longlong *plVar11;
  uint uVar12;
  int iVar13;
  int *piVar14;
  ulonglong uVar15;
  longlong *plVar16;
  longlong lVar17;
  undefined8 *puVar18;
  ulonglong uVar19;
  longlong unaff_GS_OFFSET;
  undefined4 uVar20;
  longlong *plStackX_8;
  undefined8 *puStack_6d8;
  undefined8 *puStack_6d0;
  longlong lStack_6c8;
  undefined8 uStack_6b8;
  undefined4 uStack_6b0;
  undefined4 uStack_6ac;
  undefined8 uStack_6a8;
  undefined8 uStack_6a0;
  undefined4 uStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;

  plStackX_8 = param_1;
  FUN_141416830(&DAT_14240df10);
  if ((_DAT_1423b9af0 < 3) || ((*(byte *)(_DAT_1423b9ae8 + 2) & 0x10) == 0)) {
    iVar13 = (int)((longlong)_DAT_14240df30 - (longlong)_DAT_14240df28 >> 3) + -1;
    lVar17 = (longlong)iVar13;
    if (-1 < iVar13) {
      do {
        lVar1 = _DAT_14240df28[lVar17];
        if ((((*(uint *)(lVar1 + 0x110) & 2) == 0) && ((*(uint *)(lVar1 + 0x118) & 0x200) == 0)) &&
           ((*(uint *)(lVar1 + 0x110) & 0x2010000) == 0)) {
          if (lVar1 == _DAT_14240df70) {
LAB_1415024e2:
            FUN_141504b40(lVar1);
          }
          else {
            if ((DAT_14266cea8 != '\0') && ((*(byte *)(lVar1 + 0xbdc) & 2) == 0)) {
              for (piVar14 = _DAT_142672468; piVar14 < _DAT_142672470; piVar14 = piVar14 + 1) {
                if (*piVar14 == *(int *)(lVar1 + 0xc30)) {
                  if ((int)((longlong)piVar14 - (longlong)_DAT_142672468 >> 2) != -1)
                  goto LAB_1415024e2;
                  break;
                }
              }
            }
            if ((*(int *)(lVar1 + 0x4b4) == 0) && (*(int *)(lVar1 + 0x4b8) == 0)) {
              uVar12 = FUN_140ed1c30();
              uVar12 = (uVar12 + (int)((longlong)((ulonglong)uVar12 * 0x100000003) >> 0x3f) *
                                 0x7fffffff) / 0x537c4;
              *(uint *)(lVar1 + 0x4c0) = uVar12;
              uVar20 = SUB84((double)uVar12 / 1000.0,0);
              dVar3 = (double)sub_141558db4(uVar20);
              dVar4 = (double)sub_141558dea(uVar20);
              if ((*(int *)(lVar1 + 0x4b4) != (int)(dVar3 * 10.0)) ||
                 (*(int *)(lVar1 + 0x4b8) != (int)(dVar4 * 10.0))) {
                *(int *)(lVar1 + 0x4b4) = (int)(dVar3 * 10.0);
                *(int *)(lVar1 + 0x4b8) = (int)(dVar4 * 10.0);
                *(uint *)(lVar1 + 0x118) = *(uint *)(lVar1 + 0x118) | 0x800000;
              }
            }
            uStack_6b8 = 0;
            uStack_6ac = 0;
            uStack_6a8 = 0;
            uStack_6a0 = 0;
            uStack_58 = 0;
            uStack_6b0 = 0xffffffff;
            uStack_50 = 0;
            uStack_48 = 0xffffffffffffffff;
            FUN_141502590(lVar1,&uStack_6b8);
            FUN_141522e10(lVar1,&uStack_6b8);
          }
        }
        lVar17 = lVar17 + -1;
      } while (-1 < lVar17);
    }
  }
  else {
    if ((*(int *)(**(longlong **)(unaff_GS_OFFSET + 0x58) + 0x130) < _DAT_1426c50a0) &&
       (FUN_141557efc(&DAT_1426c50a0), _DAT_1426c50a0 == -1)) {
      FUN_141557934(&UNK_1416044c0);
      FUN_141557e90(&DAT_1426c50a0);
    }
    uVar19 = (longlong)_DAT_14240df30 - (longlong)_DAT_14240df28 >> 3;
    uVar15 = (longlong)_DAT_1426c4e00 - (longlong)_DAT_1426c4df8 >> 3;
    plVar5 = _DAT_14240df28;
    plVar6 = _DAT_14240df30;
    plVar16 = _DAT_1426c4df8;
    if (uVar19 < uVar15) {
      plVar11 = _DAT_1426c4df8 + uVar19;
      _DAT_1426c4e00 = _DAT_1426c4df8 + uVar19;
    }
    else {
      plVar11 = _DAT_1426c4e00;
      if (uVar15 < uVar19) {
        if ((ulonglong)(_DAT_1426c4e08 - (longlong)_DAT_1426c4df8 >> 3) < uVar19) {
          FUN_1400720a0(&DAT_1426c4df8,uVar19);
          plVar5 = _DAT_14240df28;
          plVar6 = _DAT_14240df30;
          plVar16 = _DAT_1426c4df8;
          plVar11 = _DAT_1426c4e00;
        }
        else {
          plVar11 = _DAT_1426c4e00 + (uVar19 - uVar15);
          sub_141558a86(_DAT_1426c4e00,0);
          plVar5 = _DAT_14240df28;
          plVar6 = _DAT_14240df30;
          plVar16 = _DAT_1426c4df8;
          _DAT_1426c4e00 = plVar11;
        }
      }
    }
    for (; plVar8 = _DAT_1426c4e00, plVar7 = _DAT_14240df30, plVar5 != _DAT_14240df30;
        plVar5 = plVar5 + 1) {
      lVar17 = *plVar5;
      _DAT_14240df30 = plVar6;
      _DAT_1426c4e00 = plVar11;
      if (((*(uint *)(lVar17 + 0x110) & 0x2010002) == 0) &&
         ((*(uint *)(lVar17 + 0x118) & 0x200) == 0)) {
        *plVar16 = lVar17;
        plVar16 = plVar16 + 1;
      }
      plVar6 = _DAT_14240df30;
      plVar11 = _DAT_1426c4e00;
      _DAT_1426c4e00 = plVar8;
      _DAT_14240df30 = plVar7;
    }
    _DAT_14240df30 = plVar6;
    if (plVar16 != _DAT_1426c4e00) {
      lVar17 = (longlong)plVar11 - (longlong)_DAT_1426c4e00;
      _DAT_1426c4e00 = plVar11;
      sub_141558d8a(plVar16,plVar8,lVar17);
      plVar11 = (longlong *)(lVar17 + (longlong)plVar16);
    }
    _DAT_1426c4e00 = plVar11;
    uVar20 = FUN_141547990(&plStackX_8);
    plVar16 = plStackX_8;
    FUN_141547ba0(uVar20,plStackX_8,_DAT_1426c4e00);
    plVar5 = _DAT_1426c4df8;
    plVar6 = _DAT_1426c4e00;
    if (plVar16 != _DAT_1426c4e00) {
      _DAT_1426c4e00 = plVar16;
      plVar6 = plVar16;
    }
    for (; plVar16 = _DAT_1426c4e00, plVar5 != _DAT_1426c4e00; plVar5 = plVar5 + 1) {
      _DAT_1426c4e00 = plVar6;
      if ((*(int *)(*plVar5 + 0x4b4) == 0) && (*(int *)(*plVar5 + 0x4b8) == 0)) {
        uVar12 = FUN_140ed1c30();
        *(uint *)(*plVar5 + 0x4c0) =
             (uVar12 + (int)((longlong)((ulonglong)uVar12 * 0x100000003) >> 0x3f) * 0x7fffffff) /
             0x537c4;
        lVar17 = *plVar5;
        uVar20 = SUB84((double)*(int *)(lVar17 + 0x4c0) / 1000.0,0);
        dVar3 = (double)sub_141558db4(uVar20);
        dVar4 = (double)sub_141558dea(uVar20);
        if ((*(int *)(lVar17 + 0x4b4) != (int)(dVar3 * 10.0)) ||
           (*(int *)(lVar17 + 0x4b8) != (int)(dVar4 * 10.0))) {
          *(int *)(lVar17 + 0x4b4) = (int)(dVar3 * 10.0);
          *(int *)(lVar17 + 0x4b8) = (int)(dVar4 * 10.0);
          *(uint *)(lVar17 + 0x118) = *(uint *)(lVar17 + 0x118) | 0x800000;
        }
      }
      plVar6 = _DAT_1426c4e00;
      _DAT_1426c4e00 = plVar16;
    }
    puStack_6d8 = (undefined8 *)0x0;
    puStack_6d0 = (undefined8 *)0x0;
    lStack_6c8 = 0;
    _DAT_1426c4e00 = plVar6;
    FUN_140dea0d0(&puStack_6d8,(longlong)plVar6 - (longlong)_DAT_1426c4df8 >> 3);
    puVar9 = puStack_6d8;
    FUN_140dea6d0(&plStackX_8);
    puVar10 = puStack_6d0;
    for (puVar18 = puVar9; puVar18 != puVar10; puVar18 = puVar18 + 0xd0) {
      FUN_141522e10(*puVar18,puVar18 + 1);
    }
    if (puVar9 != (undefined8 *)0x0) {
      uVar15 = ((lStack_6c8 - (longlong)puVar9) / 0x680) * 0x680;
      puVar18 = puVar9;
      if (0xfff < uVar15) {
        uVar15 = uVar15 + 0x27;
        puVar18 = (undefined8 *)puVar9[-1];
        if (0x1f < (ulonglong)((longlong)puVar9 + (-8 - (longlong)puVar18))) {
          _invalid_parameter_noinfo_noreturn();
          pcVar2 = (code *)swi(3);
          (*pcVar2)();
          return;
        }
      }
      sub_1415575f0(puVar18,uVar15);
    }
  }
  return;
}

/* Adventure unit context consumer | VA [0x141522e10, 0x141523088) | Ghidra decompilation */

void FUN_141522e10(longlong param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  bool bVar2;
  undefined8 *puVar3;
  undefined4 *puVar4;
  int aiStack_78 [16];
  undefined8 uStack_38;
  undefined8 uStack_30;
  undefined1 uStack_26;
  undefined4 uStack_24;
  undefined8 uStack_20;
  undefined8 uStack_18;
  undefined8 uStack_10;

  FUN_141505c00();
  if (((*(short *)(param_1 + 0x800) < 1) && (*(short *)(param_1 + 0x804) < 10)) &&
     (*(int *)(param_1 + 0x978) < 100)) {
    bVar2 = false;
  }
  else {
    bVar2 = true;
  }
  if (bVar2) goto LAB_141522f14;
  aiStack_78[0] = -1;
  aiStack_78[2] = 0;
  aiStack_78[3] = 0;
  aiStack_78[8] = 0;
  aiStack_78[9] = 0;
  aiStack_78[10] = 0;
  aiStack_78[0xb] = 0;
  uStack_38 = 0;
  uStack_30 = 0;
  uStack_20 = 0;
  aiStack_78[4] = 0;
  aiStack_78[5] = 0;
  uStack_18 = 0;
  aiStack_78[1] = 0;
  uStack_24 = 0;
  uStack_26 = 0;
  uStack_10 = 0;
  aiStack_78[6] = -1;
  aiStack_78[7] = -1;
  FUN_14150bb60(param_1,aiStack_78,param_2);
  if (aiStack_78[0] == -1) {
    FUN_14150ce30(param_1);
    FUN_14150cf00(param_1,param_2);
    FUN_1402282e0(param_1,aiStack_78,param_2);
    if (aiStack_78[0] != -1) goto LAB_141522eec;
  }
  else {
LAB_141522eec:
    FUN_141511390(param_1,aiStack_78,param_2);
    if ((*(byte *)(param_1 + 0x110) & 2) != 0) {
      return;
    }
  }
  FUN_1406b14e0(param_1,param_2);
LAB_141522f14:
  if (((*(int *)(param_1 + 0xd98) != -1) || (bVar2)) ||
     (((*(uint *)(param_1 + 0x110) & 0x200) != 0 ||
      (((*(uint *)(param_1 + 0x118) & 0x180000) != 0 || (*(int *)(param_1 + 0x3d8) != -1)))))) {
    sub_140075020(param_1);
    if (bVar2) {
      puVar1 = *(undefined8 **)(param_1 + 0x7d8);
      for (puVar3 = *(undefined8 **)(param_1 + 2000); puVar3 < puVar1; puVar3 = puVar3 + 1) {
        *(undefined4 *)*puVar3 = 0xffffffff;
      }
    }
  }
  else {
    puVar3 = *(undefined8 **)(param_1 + 2000);
    while (puVar3 < *(undefined8 **)(param_1 + 0x7d8)) {
      switch(*(undefined4 *)*puVar3) {
      case 0:
      case 1:
      case 2:
      case 3:
      case 4:
      case 5:
      case 6:
      case 8:
      case 9:
      case 10:
      case 0xb:
      case 0xc:
      case 0xd:
      case 0xe:
      case 0xf:
      case 0x10:
      case 0x11:
      case 0x12:
      case 0x13:
      case 0x14:
      case 0x15:
      case 0x16:
      case 0x17:
      case 0x18:
      case 0x19:
      case 0x1a:
      case 0x1b:
        goto LAB_14152300e;
      default:
        puVar3 = puVar3 + 1;
      }
    }
    if (((*(short *)(param_1 + 0xc0) == *(short *)(param_1 + 0xa8)) &&
        (*(short *)(param_1 + 0xc2) == *(short *)(param_1 + 0xaa))) &&
       (*(short *)(param_1 + 0xc4) == *(short *)(param_1 + 0xac))) {
      if (*(longlong *)(param_1 + 0x4d8) == 0) {
        sub_140075020(param_1);
      }
      else {
        puVar4 = (undefined4 *)FUN_140662ee0();
        *puVar4 = 6;
        *(undefined2 *)(puVar4 + 2) = *(undefined2 *)(param_1 + 0xa8);
        *(undefined2 *)((longlong)puVar4 + 10) = *(undefined2 *)(param_1 + 0xaa);
        *(undefined2 *)(puVar4 + 3) = *(undefined2 *)(param_1 + 0xac);
        puVar4[4] = 10;
      }
    }
    else {
      FUN_141536190(param_1);
    }
  }
LAB_14152300e:
  return;
}
