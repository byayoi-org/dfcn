/* Parallel perception work scheduling and join | VA [0x140dea6d0, 0x140dea82f) | Ghidra decompilation */

longlong *
FUN_140dea6d0(longlong *param_1,undefined8 param_2,longlong param_3,longlong param_4,
             longlong param_5)

{
  undefined1 auVar1 [16];
  code *pcVar2;
  uint uVar3;
  longlong lVar4;
  longlong *plVar5;
  ulonglong uVar6;
  longlong lVar7;
  ulonglong uVar8;
  undefined8 uStack_68;
  ulonglong uStack_60;
  ulonglong uStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;
  longlong lStack_40;
  longlong lStack_38;

  uVar3 = __std_parallel_algorithms_hw_threads();
  uVar8 = (ulonglong)uVar3;
  if (1 < uVar8) {
    uStack_58 = param_4 - param_3 >> 3;
    if (1 < (longlong)uStack_58) {
      uStack_60 = uVar8 << 5;
      if (uStack_58 < uVar8 << 5) {
        uStack_60 = uStack_58;
      }
      uStack_68 = 0;
      auVar1._8_8_ = param_4 - param_3 >> 0x3f;
      auVar1._0_8_ = uStack_58;
      uStack_50 = SUB168(auVar1 / SEXT816((longlong)uStack_60),0);
      uStack_48 = SUB168(auVar1 % SEXT816((longlong)uStack_60),0);
      lVar7 = uStack_58 * 0x680;
      lStack_38 = param_5;
      lStack_40 = param_3;
      lVar4 = __std_create_threadpool_work(FUN_140deab80,&uStack_68,0);
      if (lVar4 != 0) {
        uVar6 = uVar8 * 4;
        if (uStack_60 < uVar8 * 4) {
          uVar6 = uStack_60;
        }
        __std_bulk_submit_threadpool_work(lVar4,uVar6);
        FUN_140deab00(&uStack_68);
        __std_wait_for_threadpool_work_callbacks(lVar4,1);
        __std_close_threadpool_work(lVar4);
        *param_1 = lVar7 + param_5;
        return param_1;
      }
      FUN_140375f00();
      pcVar2 = (code *)swi(3);
      plVar5 = (longlong *)(*pcVar2)();
      return plVar5;
    }
  }
  lVar4 = FUN_140dea870(param_3,param_4,param_5);
  *param_1 = lVar4;
  return param_1;
}

/* Atomic chunk allocation | VA [0x140deab00, 0x140deab72) | Ghidra decompilation */

void FUN_140deab00(ulonglong *param_1)

{
  longlong lVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  longlong lVar6;

  while( true ) {
    LOCK();
    uVar2 = *param_1;
    *param_1 = *param_1 + 1;
    UNLOCK();
    if (param_1[1] <= uVar2) {
      return;
    }
    uVar3 = param_1[4];
    uVar4 = param_1[3];
    uVar5 = uVar2;
    if ((longlong)uVar3 <= (longlong)uVar2) {
      uVar5 = uVar3;
    }
    lVar6 = uVar5 + uVar4 * uVar2;
    uVar5 = uVar4 + 1;
    if ((longlong)uVar3 <= (longlong)uVar2) {
      uVar5 = uVar4;
    }
    if (uVar2 == 0xffffffffffffffff) break;
    lVar1 = param_1[5] + lVar6 * 8;
    FUN_140dea870(lVar1,lVar1 + uVar5 * 8,lVar6 * 0x680 + param_1[6]);
  }
  return;
}

/* Perception kernel invocation and result slots | VA [0x140dea870, 0x140dea92c) | Ghidra decompilation */

undefined8 * FUN_140dea870(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  undefined8 uStack_688;
  undefined4 uStack_680;
  undefined4 uStack_67c;
  undefined8 uStack_678;
  undefined8 uStack_670;
  undefined4 uStack_28;
  undefined8 uStack_20;
  undefined8 uStack_18;

  for (; param_1 != param_2; param_1 = param_1 + 1) {
    uStack_688 = 0;
    uStack_678 = 0;
    uStack_670 = 0;
    uStack_67c = 0;
    uStack_28 = 0;
    uStack_680 = 0xffffffff;
    uStack_20 = 0;
    uStack_18 = 0xffffffffffffffff;
    FUN_141502590(*param_1,&uStack_688);
    *param_3 = *param_1;
    sub_141558a6e(param_3 + 1,&uStack_688,0x678);
    param_3 = param_3 + 0xd0;
  }
  return param_3;
}
