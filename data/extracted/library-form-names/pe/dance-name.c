/* Actual Ghidra decompilation; Steam	dance-name	0x1409df427	0x1409df4e0	0x1409dfaf8 */

void library_dance_name(void)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  longlong *plVar6;
  longlong lVar7;
  longlong unaff_RBP;
  undefined4 *unaff_RSI;
  undefined2 in_stack_00000030;
  
  lVar1 = *(longlong *)(unaff_RBP + -0x70);
  if (lVar1 == 0) {
    supplier_0x140067130(unaff_RBP + 0x2090);
    in_stack_00000030 = 0x11;
    supplier_0x140070b20(unaff_RBP + 0x2090,&stack0x00000030);
    uVar3 = FUN_1401fd1c0(&DAT_14250fbf0,*(longlong *)(*(longlong *)(unaff_RBP + 0x58) + 8) + 0x3b0)
    ;
    FUN_1414e3a00(0x1423f3970,unaff_RSI + 2,0x2e,uVar3,unaff_RBP + 0x2090);
    supplier_0x140067610(unaff_RBP + 0x2090);
  }
  else {
    uVar3 = FUN_1401fd1c0(&DAT_14250fbf0,*(longlong *)(*(longlong *)(unaff_RBP + 0x58) + 8) + 0x3b0)
    ;
    FUN_1414e3a00(0x1423f3970,unaff_RSI + 2,0x2e,uVar3,lVar1);
  }
  lVar1 = *(longlong *)(unaff_RBP + 0xa8);
  if (lVar1 == 0) goto code_r0x0001409df69d;
  plVar6 = (longlong *)FUN_14090edf0();
  *(undefined4 *)(plVar6 + 1) = uRam0000000142167754;
  *(undefined4 *)((longlong)plVar6 + 0xc) = uRam00000001423aa348;
  *(undefined4 *)(plVar6 + 5) = *(undefined4 *)(lVar1 + 0xe0);
  *(undefined4 *)((longlong)plVar6 + 0x2c) = *unaff_RSI;
  if ((*(longlong *)(lVar1 + 0x130) != 0) &&
     (lVar7 = *(longlong *)(*(longlong *)(lVar1 + 0x130) + 0x28), lVar7 != 0)) {
    *(undefined4 *)(plVar6 + 6) = *(undefined4 *)(lVar7 + 4);
    *(undefined4 *)((longlong)plVar6 + 0x34) =
         *(undefined4 *)(*(longlong *)(*(longlong *)(lVar1 + 0x130) + 0x28) + 8);
    *(undefined4 *)(plVar6 + 7) =
         *(undefined4 *)(*(longlong *)(*(longlong *)(lVar1 + 0x130) + 0x28) + 0xc);
  }
  if (iRam00000001418be238 == 1) {
    lVar7 = func_0x000140076b10(0x1424075f8,*(undefined4 *)(lVar1 + 0xdc));
    if (lVar7 == 0) goto code_r0x0001409df596;
    cVar2 = func_0x0001400735c0(lVar7 + 0x58,0);
    if (cVar2 == '\0') goto code_r0x0001409df596;
    func_0x0001400fcf20(plVar6 + 2,0);
  }
  else {
code_r0x0001409df596:
    iVar5 = unaff_RSI[0x38];
    if (iVar5 == -1) {
      if ((unaff_RSI[0x22] == 0) && (unaff_RSI[0x20] != -1)) {
        lVar7 = FUN_140073ba0(0x14250a378);
        if ((lVar7 != 0) &&
           ((*(int *)(lVar7 + 0x118) == 2 && (iVar5 = *(int *)(lVar7 + 0x11c), iVar5 != -1))))
        goto code_r0x0001409df5e1;
      }
      iVar5 = FUN_140073560(5);
      if (iVar5 == 0) {
        cVar2 = func_0x000140073e80(0x14250eec8,*(undefined2 *)(lVar1 + 2),
                                    *(undefined2 *)(lVar1 + 4),0xf);
        if (cVar2 == '\0') {
          iVar5 = FUN_140073560();
          *(uint *)((longlong)plVar6 + 0x3c) = 0xd3 - (uint)(iVar5 != 0);
        }
      }
    }
    else {
code_r0x0001409df5e1:
      iVar4 = FUN_140073560(2);
      if (iVar4 == 0) {
        iVar4 = FUN_140073560(5);
        if (iVar4 == 0) {
          cVar2 = func_0x000140073e80(0x14250eec8,*(undefined2 *)(lVar1 + 2),
                                      *(undefined2 *)(lVar1 + 4),0xf);
          if (cVar2 == '\0') {
            *(undefined4 *)((longlong)plVar6 + 0x3c) = 0xd1;
            *(int *)(plVar6 + 8) = iVar5;
          }
        }
        *(undefined4 *)((longlong)plVar6 + 0x44) = 0x33;
        *(int *)(plVar6 + 9) = iVar5;
      }
      else {
        *(undefined4 *)((longlong)plVar6 + 0x3c) = 0xb5;
        *(int *)(plVar6 + 8) = iVar5;
        *(undefined4 *)((longlong)plVar6 + 0x44) = 0x33;
        *(int *)(plVar6 + 9) = iVar5;
      }
    }
  }
  (**(code **)(*plVar6 + 0x128))(plVar6);
code_r0x0001409df69d:
  FUN_1415530b0(*(ulonglong *)(unaff_RBP + 0x20e0) ^ (ulonglong)&stack0x00000000);
  return;
}
