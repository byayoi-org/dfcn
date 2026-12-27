/* Actual Ghidra decompilation; Steam	dance-name	0x1409e1d97	0x1409e1e50 */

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
    supplier_0x1400670c0(unaff_RBP + 0x2090);
    in_stack_00000030 = 0x11;
    supplier_0x140070ab0(unaff_RBP + 0x2090,&stack0x00000030);
    uVar3 = FUN_1401fd210(&DAT_1425165d0,*(longlong *)(*(longlong *)(unaff_RBP + 0x58) + 8) + 0x3b0)
    ;
    FUN_1414e7f20(0x1423fa350,unaff_RSI + 2,0x2e,uVar3,unaff_RBP + 0x2090);
    supplier_0x1400675a0(unaff_RBP + 0x2090);
  }
  else {
    uVar3 = FUN_1401fd210(&DAT_1425165d0,*(longlong *)(*(longlong *)(unaff_RBP + 0x58) + 8) + 0x3b0)
    ;
    FUN_1414e7f20(0x1423fa350,unaff_RSI + 2,0x2e,uVar3,lVar1);
  }
  lVar1 = *(longlong *)(unaff_RBP + 0xa8);
  if (lVar1 == 0) goto code_r0x0001409e200d;
  plVar6 = (longlong *)FUN_140911760();
  *(undefined4 *)(plVar6 + 1) = uRam000000014216e154;
  *(undefined4 *)((longlong)plVar6 + 0xc) = uRam00000001423b0d58;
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
  if (iRam00000001418c4238 == 1) {
    lVar7 = func_0x000140076aa0(0x14240dfd8,*(undefined4 *)(lVar1 + 0xdc));
    if (lVar7 == 0) goto code_r0x0001409e1f06;
    cVar2 = func_0x000140073550(lVar7 + 0x58,0);
    if (cVar2 == '\0') goto code_r0x0001409e1f06;
    func_0x0001400fcfe0(plVar6 + 2,0);
  }
  else {
code_r0x0001409e1f06:
    iVar5 = unaff_RSI[0x38];
    if (iVar5 == -1) {
      if ((unaff_RSI[0x22] == 0) && (unaff_RSI[0x20] != -1)) {
        lVar7 = FUN_140073b30(0x142510d58);
        if ((lVar7 != 0) &&
           ((*(int *)(lVar7 + 0x118) == 2 && (iVar5 = *(int *)(lVar7 + 0x11c), iVar5 != -1))))
        goto code_r0x0001409e1f51;
      }
      iVar5 = FUN_1400734f0(5);
      if (iVar5 == 0) {
        cVar2 = func_0x000140073e10(0x1425158a8,*(undefined2 *)(lVar1 + 2),
                                    *(undefined2 *)(lVar1 + 4),0xf);
        if (cVar2 == '\0') {
          iVar5 = FUN_1400734f0();
          *(uint *)((longlong)plVar6 + 0x3c) = 0xd3 - (uint)(iVar5 != 0);
        }
      }
    }
    else {
code_r0x0001409e1f51:
      iVar4 = FUN_1400734f0(2);
      if (iVar4 == 0) {
        iVar4 = FUN_1400734f0(5);
        if (iVar4 == 0) {
          cVar2 = func_0x000140073e10(0x1425158a8,*(undefined2 *)(lVar1 + 2),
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
code_r0x0001409e200d:
  FUN_1415575d0(*(ulonglong *)(unaff_RBP + 0x20e0) ^ (ulonglong)&stack0x00000000);
  return;
}

