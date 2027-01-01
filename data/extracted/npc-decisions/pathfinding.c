/* Connectivity lookup with conditional reindex | VA [0x14010c740, 0x14010c7f9) | Ghidra decompilation */

undefined4 FUN_14010c740(longlong param_1,short param_2,short param_3,short param_4)

{
  longlong lVar1;
  undefined4 uVar2;

  if (*(char *)(param_1 + 0x134c0c) != '\0') {
    FUN_141059c50();
  }
  if (((((param_2 < 0) || (*(int *)(param_1 + 0x116bec) <= (int)param_2)) || (param_3 < 0)) ||
      ((*(int *)(param_1 + 0x116bf0) <= (int)param_3 || (param_4 < 0)))) ||
     ((*(int *)(param_1 + 0x116bf4) <= (int)param_4 ||
      ((*(longlong *)(param_1 + 0x116bb8) == 0 ||
       (lVar1 = *(longlong *)
                 (*(longlong *)
                   (*(longlong *)
                     (*(longlong *)(param_1 + 0x116bb8) + ((ulonglong)(longlong)param_2 >> 4) * 8) +
                   ((ulonglong)(longlong)param_3 >> 4) * 8) + (longlong)param_4 * 8), lVar1 == 0))))
     )) {
    uVar2 = 0;
  }
  else {
    uVar2 = *(undefined4 *)
             (lVar1 + 0x11a0 +
             ((ulonglong)((int)param_2 & 0xf) * 0x10 + (ulonglong)((int)param_3 & 0xf)) * 4);
  }
  return uVar2;
}

/* Connectivity reindex markers | parent VA [0x141059c50, 0x14105adeb) | Ghidra excerpt (parent range) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141059c50(longlong param_1)
/* ... */
*(undefined4 *)(param_1 + 0x26d458) = 1;
*(undefined1 *)(param_1 + 0x134c0c) = 0;
if (1999999999 < *(int *)(param_1 + 0x26d44c)) {
  *(undefined1 *)(param_1 + 0x26d450) = 1;
}
lVar45 = param_1;
if (*(char *)(param_1 + 0x26d450) == '\0') {
  iStack_a4 = *(int *)(param_1 + 0x26d44c) + 300000;
}
else {
  FUN_14145a830();
  iStack_a4 = 5;
  *(undefined1 *)(lVar45 + 0x26d450) = 0;
}
*(int *)(lVar45 + 0x26d44c) = iStack_a4;
/* ... */

/* Destination and route reset for unit and mount | VA [0x140074e30, 0x140075019) | Ghidra decompilation */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140074e30(longlong param_1,short param_2,short param_3,short param_4,int param_5)

{
  int iVar1;
  int iVar2;
  longlong lVar3;
  int iVar4;
  int iVar5;
  int iVar6;

  if ((((*(short *)(param_1 + 0xc6) != param_5) || (*(short *)(param_1 + 0xc0) != param_2)) ||
      (*(short *)(param_1 + 0xc2) != param_3)) || (*(short *)(param_1 + 0xc4) != param_4)) {
    *(short *)(param_1 + 0xc0) = param_2;
    *(short *)(param_1 + 0xc2) = param_3;
    *(short *)(param_1 + 0xc4) = param_4;
    *(short *)(param_1 + 0xc6) = (short)param_5;
    if (*(longlong *)(param_1 + 200) != *(longlong *)(param_1 + 0xd0)) {
      *(longlong *)(param_1 + 0xd0) = *(longlong *)(param_1 + 200);
    }
    if (*(longlong *)(param_1 + 0xe0) != *(longlong *)(param_1 + 0xe8)) {
      *(longlong *)(param_1 + 0xe8) = *(longlong *)(param_1 + 0xe0);
    }
    if (*(longlong *)(param_1 + 0xf8) != *(longlong *)(param_1 + 0x100)) {
      *(longlong *)(param_1 + 0x100) = *(longlong *)(param_1 + 0xf8);
    }
    if (((*(uint *)(param_1 + 0x110) & 0x200) != 0) && (*(short *)(param_1 + 0x3e0) == 0)) {
      iVar1 = *(int *)(param_1 + 0x3dc);
      iVar6 = (int)(_DAT_14240df18 - _DAT_14240df10 >> 3);
      if ((iVar6 != 0) && (iVar1 != -1)) {
        iVar5 = 0;
        iVar6 = iVar6 + -1;
        if (-1 < iVar6) {
          do {
            iVar4 = iVar5 + iVar6 >> 1;
            lVar3 = *(longlong *)(_DAT_14240df10 + (longlong)iVar4 * 8);
            if (*(int *)(lVar3 + 0x130) == iVar1) goto LAB_140074f6e;
            iVar2 = iVar4 + -1;
            if (*(int *)(lVar3 + 0x130) < iVar1) {
              iVar2 = iVar6;
              iVar5 = iVar4 + 1;
            }
            iVar6 = iVar2;
          } while (iVar5 <= iVar6);
        }
        lVar3 = 0;
LAB_140074f6e:
        if ((lVar3 != 0) &&
           (((*(short *)(param_1 + 0xc6) != param_5 || (*(short *)(lVar3 + 0xc0) != param_2)) ||
            ((*(short *)(lVar3 + 0xc2) != param_3 || (*(short *)(lVar3 + 0xc4) != param_4)))))) {
          *(short *)(lVar3 + 0xc0) = param_2;
          *(short *)(lVar3 + 0xc2) = param_3;
          *(short *)(lVar3 + 0xc4) = param_4;
          *(short *)(lVar3 + 0xc6) = (short)param_5;
          if (*(longlong *)(lVar3 + 200) != *(longlong *)(lVar3 + 0xd0)) {
            *(longlong *)(lVar3 + 0xd0) = *(longlong *)(lVar3 + 200);
          }
          if (*(longlong *)(lVar3 + 0xe0) != *(longlong *)(lVar3 + 0xe8)) {
            *(longlong *)(lVar3 + 0xe8) = *(longlong *)(lVar3 + 0xe0);
          }
          if (*(longlong *)(lVar3 + 0xf8) != *(longlong *)(lVar3 + 0x100)) {
            *(longlong *)(lVar3 + 0x100) = *(longlong *)(lVar3 + 0xf8);
          }
        }
      }
    }
  }
  return;
}

/* Route arrays, destination and world pathfinder call | parent VA [0x1413d5650, 0x1413d6629) | Ghidra excerpt (parent range) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1413d5650(longlong param_1)
/* ... */
lStack_1c0 = param_1 + 0xf8;
lStack_1c8 = param_1 + 0xe0;
lStack_1d0 = param_1 + 200;
uStack_1a8 = 0;
uStack_1b0 = 0;
uStack_1d8 = *(undefined2 *)(param_1 + 0xc4);
uStack_1e0 = *(undefined2 *)(param_1 + 0xc2);
puStack_1e8 = (undefined2 *)CONCAT62(puStack_1e8._2_6_,*(undefined2 *)(param_1 + 0xc0));
uStack_1b8 = uVar14;
iVar15 = FUN_140dc57f0(0x1423fa350,*(undefined2 *)(param_1 + 0xa8),*(undefined2 *)(param_1 + 0xaa)
                       ,*(undefined2 *)(param_1 + 0xac));
/* ... */

/* Shared search state initialization | parent VA [0x140dc57f0, 0x140dc7418) | Ghidra excerpt (parent range) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8
FUN_140dc57f0(longlong param_1,ushort param_2,ushort param_3,ushort param_4,ushort param_5,
             ushort param_6,ushort param_7,longlong *param_8,longlong *param_9,longlong *param_10,
             uint param_11,char param_12,int param_13,char param_14,char param_15)
/* ... */
if (1999999999 < *(int *)(param_1 + 0x26d44c)) {
  *(undefined1 *)(param_1 + 0x26d450) = 1;
}
uVar29 = 1;
if (*(char *)(param_1 + 0x26d450) == '\0') {
  iVar16 = *(int *)(param_1 + 0x26d44c) + 2500000;
}
else {
  FUN_14145a830(param_1);
  iVar16 = (int)uVar29;
  *(undefined1 *)(param_1 + 0x26d450) = 0;
}
sVar6 = (short)uVar29;
*(int *)(param_1 + 0x26d44c) = iVar16;
if (59999 < *(ushort *)(param_1 + 0x26d452)) {
  *(char *)(param_1 + 0x26d454) = (char)uVar29;
}
if (*(char *)(param_1 + 0x26d454) == '\0') {
  sVar6 = *(ushort *)(param_1 + 0x26d452) + 0xa0;
}
else {
  FUN_14145a890(param_1);
  *(undefined1 *)(param_1 + 0x26d454) = 0;
}
iStack_64 = 0;
*(short *)(param_1 + 0x26d452) = sVar6;
iVar14 = (int)(short)param_2 - (int)(short)param_5;
*(ushort *)(param_1 + 0x26d43e) = param_7;
*(ushort *)(param_1 + 0x26d43a) = param_5;
iVar16 = -iVar14;
*(undefined4 *)(param_1 + 0x26d430) = 0;
if (iVar16 < 0) {
  iVar16 = iVar14;
}
*(ushort *)(param_1 + 0x26d434) = param_2;
*(ushort *)(param_1 + 0x26d436) = param_3;
*(ushort *)(param_1 + 0x26d438) = param_4;
*(ushort *)(param_1 + 0x26d43c) = param_6;
iVar14 = -(uVar33 - (int)(short)param_6);
*(int *)(param_1 + 0x26d440) = iVar16;
if (iVar14 < 0) {
  iVar14 = uVar33 - (int)(short)param_6;
}
*(int *)(param_1 + 0x26d444) = iVar14;
iVar27 = -(uVar37 - (int)(short)param_7);
if (iVar27 < 0) {
  iVar27 = uVar37 - (int)(short)param_7;
}
*(int *)(param_1 + 0x26d448) = iVar27;
/* ... */
