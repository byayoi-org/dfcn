/* Actual Ghidra decompilation; Steam	form-selector	0x1414e3a00	0x1414e3da0	0x1414e3df5 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1414e3a00(longlong param_1,undefined8 param_2,short param_3,undefined4 param_4,
                  longlong *param_5)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  char cVar4;
  longlong lVar5;
  int *piVar6;
  int *piVar7;
  undefined1 *puVar8;
  int *piVar9;
  undefined4 uVar10;
  undefined1 auStack_358 [32];
  undefined8 *puStack_338;
  longlong *plStack_330;
  undefined4 uStack_328;
  longlong lStack_320;
  longlong lStack_318;
  undefined8 uStack_310;
  int *piStack_308;
  int *piStack_300;
  undefined8 uStack_2f8;
  longlong lStack_2f0;
  undefined8 uStack_2e8;
  undefined8 uStack_2e0;
  undefined8 uStack_2d8;
  undefined8 uStack_2d0;
  undefined8 uStack_2c8;
  undefined8 uStack_2c0;
  undefined8 uStack_2b8;
  undefined8 uStack_2b0;
  undefined8 uStack_2a8;
  undefined1 auStack_298 [144];
  undefined1 auStack_208 [144];
  undefined1 auStack_178 [144];
  undefined1 auStack_e8 [144];
  ulonglong uStack_58;
  
  uStack_58 = _DAT_1418be040 ^ (ulonglong)auStack_358;
  puStack_338 = (undefined8 *)&UNK_140067150;
  uStack_328 = param_4;
  lStack_2f0 = param_1;
  FUN_141553708(auStack_298,0x18,6,supplier_0x140067130);
  puStack_338 = (undefined8 *)&UNK_140067150;
  FUN_141553708(auStack_208,0x18,6,supplier_0x140067130);
  puStack_338 = (undefined8 *)&UNK_140067150;
  FUN_141553708(auStack_178,0x18,6,supplier_0x140067130);
  puStack_338 = (undefined8 *)&UNK_140067150;
  FUN_141553708(auStack_e8,0x18,6,supplier_0x140067130);
  uVar10 = 0;
  piStack_308 = (int *)0x0;
  piStack_300 = (int *)0x0;
  uStack_2f8 = 0;
  uStack_2b8 = 0;
  uStack_2b0 = 0;
  uStack_2a8 = 0;
  lStack_320 = 0;
  lStack_318 = 0;
  uStack_310 = 0;
  uStack_2d0 = 0;
  uStack_2c8 = 0;
  uStack_2c0 = 0;
  uStack_2e8 = 0;
  uStack_2e0 = 0;
  uStack_2d8 = 0;
  iVar2 = (int)(param_5[1] - *param_5 >> 1) + -1;
  lVar5 = (longlong)iVar2;
  if (-1 < iVar2) {
    do {
      FUN_14076ca80(*(undefined2 *)(*param_5 + lVar5 * 2),&uStack_2d0,&uStack_2e8);
      FUN_1403d06d0(&piStack_308,&uStack_2d0);
      uVar10 = FUN_1403d06d0(&lStack_320,&uStack_2e8);
      lVar5 = lVar5 + -1;
    } while (-1 < lVar5);
  }
  piVar1 = piStack_300;
  iVar2 = (int)(lStack_318 - lStack_320 >> 2) + -1;
  lVar5 = lStack_318;
  if (-1 < iVar2) {
    piVar9 = (int *)(lStack_320 + (longlong)iVar2 * 4);
    piVar6 = piVar9 + 1;
    piVar7 = piStack_308;
    do {
      for (piVar3 = piVar7; piVar3 != piVar1; piVar3 = piVar3 + 1) {
        cVar4 = '\x01';
        if (piVar3 < piVar1) {
          cVar4 = -1;
        }
        if (-1 < cVar4) break;
        if (*piVar3 == *piVar9) {
          if ((int)((longlong)piVar3 - (longlong)piVar7 >> 2) != -1) {
            uVar10 = supplier_0x14155486a(piVar6 + -1,piVar6,lVar5 - (longlong)piVar6);
            lVar5 = lVar5 + -4;
            piVar7 = piStack_308;
          }
          break;
        }
      }
      piVar6 = piVar6 + -1;
      piVar9 = piVar9 + -1;
      iVar2 = iVar2 + -1;
      param_1 = lStack_2f0;
      param_4 = uStack_328;
    } while (-1 < iVar2);
  }
  lStack_318 = lVar5;
  plStack_330 = &lStack_320;
  puStack_338 = &uStack_2b8;
  FUN_140d4eb70(uVar10,auStack_298,auStack_178,&piStack_308);
  if ((int)param_3 - 0x12U < 0x25) {
                    /* WARNING: Switch is manually overridden */
    switch((&UNK_1414e3dd0)[(int)((int)param_3 - 0x12U)]) {
    case 0:
      puVar8 = (undefined1 *)(param_1 + 0x11f208);
      break;
    case 1:
      puVar8 = (undefined1 *)(param_1 + 0x11f328);
      break;
    case 2:
      puVar8 = (undefined1 *)(param_1 + 0x11f448);
      break;
    case 3:
      goto override_jmp_1414e3c58_case_1;
    case 4:
      puVar8 = (undefined1 *)(param_1 + 0x120408);
      break;
    case 5:
      puVar8 = (undefined1 *)(param_1 + 0x120528);
      break;
    case 6:
      puVar8 = (undefined1 *)(param_1 + 0x120648);
      break;
    case 7:
      puVar8 = (undefined1 *)(param_1 + 0x120768);
      break;
    case 8:
      puVar8 = (undefined1 *)(param_1 + 0x120888);
      break;
    case 9:
      puVar8 = (undefined1 *)(param_1 + 0x120ac8);
      break;
    case 10:
      puVar8 = (undefined1 *)(param_1 + 0x120e28);
    }
  }
  else {
override_jmp_1414e3c58_case_1:
    puVar8 = auStack_298;
  }
  puStack_338 = (undefined8 *)auStack_298;
  FUN_140aac300(param_2,param_4,param_3,puVar8);
  FUN_140070d80(&uStack_2e8);
  FUN_140070d80(&uStack_2d0);
  FUN_140070d80(&lStack_320);
  FUN_140070d80(&uStack_2b8);
  FUN_140070d80(&piStack_308);
  FUN_14155311c(auStack_e8,0x18,6,&UNK_140067150);
  FUN_14155311c(auStack_178,0x18,6,&UNK_140067150);
  FUN_14155311c(auStack_208,0x18,6,&UNK_140067150);
  FUN_14155311c(auStack_298,0x18,6,&UNK_140067150);
  FUN_1415530b0(uStack_58 ^ (ulonglong)auStack_358);
  return;
}
