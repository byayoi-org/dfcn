/* CombatSeekAmmo and nested action dispatch | parent VA [0x14151ff10, 0x141522e02) | Ghidra excerpt (parent range) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14151ff10(longlong param_1,int *param_2,longlong *param_3)
/* ... */
if ((*(longlong *)(param_1 + 0x4d8) == 0) && (lVar29 = sub_140074d70(param_1,0x53), lVar29 == 0)
   ) {
  FUN_140074da0(param_1,0x53,500);
  piVar34 = (int *)FUN_1413e8e50(param_1);
  *(uint *)(param_1 + 0x280) = *(uint *)(param_1 + 0x280) | 1;
  sub_140674540(aiStack_368);
  plStack_530 = (longlong *)CONCAT44(plStack_530._4_4_,100);
  piStack_538 = piVar34;
  FUN_140a268e0(param_1,aiStack_368,plStack_4d0,1);
  cVar13 = '\0';
  if (aiStack_368[0] == 0x24) {
    FUN_141511390(param_1,aiStack_368,plStack_4d0);
    goto LAB_141522cda;
  }
}
/* ... */

/* ArcherReposition choice, route and movement action | parent VA [0x14151ff10, 0x141522e02) | Ghidra excerpt (parent range) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14151ff10(longlong param_1,int *param_2,longlong *param_3)
/* ... */
lVar25 = lStack_3c8;
if (lStack_3c0 - lStack_3c8 >> 1 != 0) {
  iVar21 = FUN_1400734f0();
  sVar15 = *(short *)(lVar25 + (longlong)iVar21 * 2);
  sVar47 = *(short *)((longlong)ppppuStack_428 + (longlong)iVar21 * 2);
  piStack_538 = (int *)CONCAT44(piStack_538._4_4_,0xd8);
  FUN_140074e30(param_1,sVar15,sVar47,*(undefined2 *)(param_1 + 0xac));
  uVar22 = FUN_141364610(param_1,0,1);
  *(undefined4 *)(param_1 + 0xc60) = uVar22;
  FUN_1413d5650(param_1);
  *(undefined4 *)(param_1 + 0xc60) = 0;
  iVar21 = FUN_141351130(param_1,1,1,&piStack_458);
  if ((sVar15 != *(short *)(param_1 + 0xa8)) && (sVar47 != *(short *)(param_1 + 0xaa))) {
    iVar21 = (int)((iVar21 * 0x16a >> 0x1f & 0xffU) + iVar21 * 0x16a) >> 8;
  }
  iVar55 = FUN_1400734f0(100);
  iVar43 = iVar21 / 100 + 1;
  if (iVar21 % 100 <= iVar55) {
    iVar43 = iVar21 / 100;
  }
  puVar28 = (undefined4 *)FUN_140662ee0(param_1);
  *puVar28 = 0;
  *(undefined2 *)(puVar28 + 2) = *(undefined2 *)(param_1 + 0xa8);
  *(undefined2 *)((longlong)puVar28 + 10) = *(undefined2 *)(param_1 + 0xaa);
  *(undefined2 *)(puVar28 + 3) = *(undefined2 *)(param_1 + 0xac);
  puVar28[4] = iVar43;
  puVar28[5] = iVar43;
  if (piStack_458 == (int *)0x0) {
    puVar28[6] = 0;
  }
  else {
    iVar21 = piStack_458[5];
    puVar28[6] = iVar21;
    if (((5 < iVar21) && (1 < iVar43)) &&
       (puVar28[6] = iVar21 / iVar43, iVar21 / iVar43 < 5)) {
      puVar28[6] = 5;
    }
  }
/* ... */

/* Bounded random choice | VA [0x1400734f0, 0x140073543) | Ghidra decompilation */

ulonglong FUN_1400734f0(uint param_1)

{
  uint uVar1;

  if (param_1 < 2) {
    return 0;
  }
  uVar1 = FUN_140ed1c30();
  return (ulonglong)(uVar1 + (int)((longlong)((ulonglong)uVar1 * 0x100000003) >> 0x3f) * 0x7fffffff)
         / (ulonglong)((int)(0x7fffffff / (ulonglong)param_1) + 1);
}
