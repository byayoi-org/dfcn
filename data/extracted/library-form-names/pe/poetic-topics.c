/* Actual Ghidra decompilation; Steam	poetic-topics	0x1409ead0b	0x1409eb546	0x1409eb99c */

void library_poetic_topics(void)

{
  char cVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  longlong lVar5;
  int *piVar6;
  undefined2 *puVar7;
  undefined4 *puVar8;
  undefined1 *puVar9;
  undefined8 uVar10;
  longlong *plVar11;
  longlong lVar12;
  longlong unaff_RBX;
  longlong *unaff_RBP;
  undefined8 in_stack_00000030;
  undefined2 in_stack_00000038;
  longlong in_stack_00000040;
  longlong *in_stack_00000048;
  undefined2 in_stack_00000060;
  undefined4 *in_stack_00000068;
  longlong *in_stack_00000070;
  longlong *in_stack_00000078;
  
  supplier_0x140067130(unaff_RBP + -0xf);
  uVar2 = *(int *)(unaff_RBX + 0xd4) - 5;
  if (0xf < uVar2) goto override_jmp_1409ead6e_case_1;
                    /* WARNING: Switch is manually overridden */
  switch(uVar2) {
  case 0:
    in_stack_00000038 = 0x7f;
    supplier_0x140071c60(unaff_RBP + -0xf,&stack0x00000038);
    break;
  case 3:
    in_stack_00000038 = 0x4b;
    supplier_0x140071c60(unaff_RBP + -0xf,&stack0x00000038);
    break;
  case 4:
    in_stack_00000038 = 0x3c;
    supplier_0x140071c60(unaff_RBP + -0xf,&stack0x00000038);
    break;
  case 5:
    in_stack_00000038 = 0xb;
    supplier_0x140071c60(unaff_RBP + -0xf,&stack0x00000038);
    in_stack_00000038 = 0x1e;
    supplier_0x140071c60(unaff_RBP + -0xf,&stack0x00000038);
    break;
  case 6:
    in_stack_00000038 = 0x11;
    supplier_0x140071c60(unaff_RBP + -0xf,&stack0x00000038);
    in_stack_00000038 = 0x22;
    supplier_0x140071c60(unaff_RBP + -0xf,&stack0x00000038);
    in_stack_00000038 = 0x2b;
    goto LAB_1409eaeca;
  case 7:
    in_stack_00000038 = 0x71;
    supplier_0x140071c60(unaff_RBP + -0xf,&stack0x00000038);
    break;
  case 8:
    in_stack_00000038 = 0x7a;
    supplier_0x140071c60(unaff_RBP + -0xf,&stack0x00000038);
    break;
  case 9:
    in_stack_00000038 = 0x30;
    supplier_0x140071c60(unaff_RBP + -0xf,&stack0x00000038);
    break;
  case 10:
    in_stack_00000038 = 0x42;
    supplier_0x140071c60(unaff_RBP + -0xf,&stack0x00000038);
    in_stack_00000038 = 0x43;
    goto LAB_1409eaeca;
  case 0xb:
    in_stack_00000038 = 0x15;
    goto LAB_1409eaeca;
  case 0xc:
    in_stack_00000038 = 0x59;
    supplier_0x140071c60(unaff_RBP + -0xf,&stack0x00000038);
    in_stack_00000038 = 0x81;
LAB_1409eaeca:
    supplier_0x140071c60(unaff_RBP + -0xf,&stack0x00000038);
    break;
  case 0xe:
    lVar5 = FUN_1400693f0(0x14251c138,*(undefined4 *)(unaff_RBX + 0xd8));
    if (((lVar5 != 0) && (*(longlong **)(lVar5 + 0x130) != (longlong *)0x0)) &&
       (lVar12 = **(longlong **)(lVar5 + 0x130), lVar12 != 0)) {
      supplier_0x140070870(lVar12,&stack0x00000078);
      supplier_0x140070860(**(undefined8 **)(lVar5 + 0x130),&stack0x00000070);
      for (; in_stack_00000078 < in_stack_00000070;
          in_stack_00000078 = (longlong *)((longlong)in_stack_00000078 + 2)) {
        supplier_0x140071c60(unaff_RBP + -0xf,in_stack_00000078);
      }
    }
    break;
  case 0xf:
    if (*(int *)(unaff_RBX + 0xd8) != -1) {
      in_stack_00000038 = (undefined2)*(int *)(unaff_RBX + 0xd8);
      supplier_0x140070b20(unaff_RBP + -0xf,&stack0x00000038);
    }
  }
override_jmp_1409ead6e_case_1:
  supplier_0x140070d70(&stack0x00000048,*(undefined8 *)(unaff_RBX + 0x90));
  supplier_0x140070d70(&stack0x00000070,*(undefined8 *)(unaff_RBX + 0x98));
LAB_1409eafa0:
  puVar8 = in_stack_00000068;
  if (in_stack_00000070 <= in_stack_00000048) {
    if ((unaff_RBP[-0xe] - unaff_RBP[-0xf] & 0xfffffffffffffffeU) == 0) {
      in_stack_00000038 = 0x55;
      supplier_0x140071c60(unaff_RBP + -0xf,&stack0x00000038);
    }
    uVar3 = FUN_1401fd1c0(&DAT_14250fbf0,*(longlong *)(unaff_RBP[-5] + 8) + 0x3b0);
    FUN_1414e3a00(0x1423f3970,puVar8 + 2,0x2c,uVar3,unaff_RBP + -0xf);
    lVar5 = *unaff_RBP;
    if (lVar5 != 0) {
      plVar11 = (longlong *)FUN_14090ea70();
      *(undefined4 *)(plVar11 + 1) = uRam0000000142167754;
      *(undefined4 *)((longlong)plVar11 + 0xc) = uRam00000001423aa348;
      *(undefined4 *)(plVar11 + 5) = *(undefined4 *)(lVar5 + 0xe0);
      *(undefined4 *)((longlong)plVar11 + 0x2c) = *in_stack_00000068;
      if ((*(longlong *)(lVar5 + 0x130) != 0) &&
         (lVar12 = *(longlong *)(*(longlong *)(lVar5 + 0x130) + 0x28), lVar12 != 0)) {
        *(undefined4 *)(plVar11 + 6) = *(undefined4 *)(lVar12 + 4);
        *(undefined4 *)((longlong)plVar11 + 0x34) =
             *(undefined4 *)(*(longlong *)(*(longlong *)(lVar5 + 0x130) + 0x28) + 8);
        *(undefined4 *)(plVar11 + 7) =
             *(undefined4 *)(*(longlong *)(*(longlong *)(lVar5 + 0x130) + 0x28) + 0xc);
      }
      if ((((iRam00000001418be238 == 1) && (*(int *)(lVar5 + 0xdc) != -1)) &&
          (lVar12 = FUN_1400bb3f0(*(int *)(lVar5 + 0xdc),0x1424075f8), lVar12 != 0)) &&
         ((0 < *(int *)(lVar12 + 0x60) && ((**(byte **)(lVar12 + 0x58) & 1) != 0)))) {
        if (0 < (int)plVar11[3]) {
          *(byte *)plVar11[2] = *(byte *)plVar11[2] & 0xfe;
        }
      }
      else {
        uVar2 = FUN_140ece790();
        if ((uVar2 + (int)((longlong)((ulonglong)uVar2 * 0x100000003) >> 0x3f) * 0x7fffffff <
             0x1999999a) &&
           (cVar1 = func_0x000140073e80(0x14250eec8,*(undefined2 *)(lVar5 + 2),
                                        *(undefined2 *)(lVar5 + 4),0xf), cVar1 == '\0')) {
          iVar4 = FUN_140073560();
          *(uint *)((longlong)plVar11 + 0x3c) = 0xd3 - (uint)(iVar4 != 0);
        }
      }
      (**(code **)(*plVar11 + 0x128))(plVar11);
    }
    FUN_140070de0(unaff_RBP + -0xf);
    FUN_1415530b0(unaff_RBP[0x44] ^ (ulonglong)&stack0x00000000);
    return;
  }
  uVar2 = *(int *)(*in_stack_00000048 + 0x184) - 5;
  if (0xf < uVar2) goto override_jmp_1409eafd9_case_1;
                    /* WARNING: Switch is manually overridden */
  switch(uVar2) {
  case 0:
    in_stack_00000030._4_2_ = 0x7f;
    goto LAB_1409eb1ea;
  case 3:
    in_stack_00000030._4_2_ = 0x4b;
    goto LAB_1409eb1ea;
  case 4:
    in_stack_00000030._4_2_ = 0x3c;
    goto LAB_1409eb1ea;
  case 5:
    in_stack_00000030._4_2_ = 0xb;
    supplier_0x140070b20(unaff_RBP + -0xf,(longlong)&stack0x00000030 + 4);
    in_stack_00000030._4_2_ = 0x1e;
    goto LAB_1409eb1ea;
  case 6:
    in_stack_00000030._4_2_ = 0x11;
    supplier_0x140071c60(unaff_RBP + -0xf,(longlong)&stack0x00000030 + 4);
    in_stack_00000030._4_2_ = 0x22;
    supplier_0x140071c60(unaff_RBP + -0xf,(longlong)&stack0x00000030 + 4);
    in_stack_00000030._4_2_ = 0x2b;
    supplier_0x140071c60(unaff_RBP + -0xf,(longlong)&stack0x00000030 + 4);
    break;
  case 7:
    in_stack_00000030._4_2_ = 0x71;
    supplier_0x140071c60(unaff_RBP + -0xf,(longlong)&stack0x00000030 + 4);
    break;
  case 8:
    in_stack_00000030._4_2_ = 0x7a;
    supplier_0x140071c60(unaff_RBP + -0xf,(longlong)&stack0x00000030 + 4);
    break;
  case 9:
    in_stack_00000030._4_2_ = 0x30;
    supplier_0x140071c60(unaff_RBP + -0xf,(longlong)&stack0x00000030 + 4);
    break;
  case 10:
    in_stack_00000030._4_2_ = 0x42;
    supplier_0x140071c60(unaff_RBP + -0xf,(longlong)&stack0x00000030 + 4);
    in_stack_00000030._4_2_ = 0x43;
    supplier_0x140071c60(unaff_RBP + -0xf,(longlong)&stack0x00000030 + 4);
    goto LAB_1409eb1fd;
  case 0xb:
    in_stack_00000030._4_2_ = 0x15;
    goto LAB_1409eb1ea;
  case 0xc:
    in_stack_00000030._4_2_ = 0x59;
    supplier_0x140071c60(unaff_RBP + -0xf,(longlong)&stack0x00000030 + 4);
    in_stack_00000030._4_2_ = 0x81;
LAB_1409eb1ea:
    plVar11 = (longlong *)((longlong)&stack0x00000030 + 4);
LAB_1409eb1ef:
    supplier_0x140070b20(unaff_RBP + -0xf,plVar11);
    break;
  case 0xe:
    plVar11 = (longlong *)supplier_0x140070440(&stack0x00000048);
    lVar5 = FUN_1400693f0(0x14251c138,*(undefined4 *)(*plVar11 + 0x188));
    if (((lVar5 != 0) && (*(longlong **)(lVar5 + 0x130) != (longlong *)0x0)) &&
       (lVar12 = **(longlong **)(lVar5 + 0x130), lVar12 != 0)) {
      supplier_0x140070870(lVar12,&stack0x00000078);
      supplier_0x140070860(**(undefined8 **)(lVar5 + 0x130),unaff_RBP + -6);
      for (; in_stack_00000078 != (longlong *)unaff_RBP[-6];
          in_stack_00000078 = (longlong *)((longlong)in_stack_00000078 + 2)) {
        cVar1 = '\x01';
        if (in_stack_00000078 < (longlong *)unaff_RBP[-6]) {
          cVar1 = -1;
        }
        if (-1 < cVar1) break;
        supplier_0x140071c60(unaff_RBP + -0xf,in_stack_00000078);
      }
    }
    break;
  case 0xf:
    if (*(int *)(*in_stack_00000048 + 0x188) == -1) break;
    plVar11 = (longlong *)supplier_0x140070440(&stack0x00000048);
    *(undefined2 *)(unaff_RBP + -0x10) = *(undefined2 *)(*plVar11 + 0x188);
    plVar11 = unaff_RBP + -0x10;
    goto LAB_1409eb1ef;
  }
override_jmp_1409eafd9_case_1:
LAB_1409eb1fd:
  supplier_0x140070d70
            (unaff_RBP + -0xc,*(undefined8 *)(*in_stack_00000048 + 0xf8),*in_stack_00000048 + 0xf8);
  supplier_0x140070d70
            (unaff_RBP + -4,*(undefined8 *)(*in_stack_00000048 + 0x100),*in_stack_00000048 + 0xf8);
  supplier_0x140070d70
            (&stack0x00000040,*(undefined8 *)(*in_stack_00000048 + 0x110),*in_stack_00000048 + 0x110
            );
  supplier_0x140070d70
            (unaff_RBP + -3,*(undefined8 *)(*in_stack_00000048 + 0x118),*in_stack_00000048 + 0x110);
LAB_1409eb280:
  piVar6 = (int *)unaff_RBP[-0xc];
  if (piVar6 == (int *)unaff_RBP[-4]) goto LAB_1409eb4cc;
  cVar1 = '\x01';
  if (piVar6 < (int *)unaff_RBP[-4]) {
    cVar1 = -1;
  }
  if (-1 < cVar1) goto LAB_1409eb4cc;
  if (*piVar6 - 5U < 0x10) {
                    /* WARNING: Switch is manually overridden */
    switch(*piVar6 - 5U) {
    case 0:
      in_stack_00000030._4_2_ = 0x7f;
      break;
    default:
      goto override_jmp_1409eb2c5_case_1;
    case 3:
      in_stack_00000030._4_2_ = 0x4b;
      break;
    case 4:
      in_stack_00000030._4_2_ = 0x3c;
      break;
    case 5:
      in_stack_00000030._4_2_ = 0xb;
      supplier_0x140070b20(unaff_RBP + -0xf,(longlong)&stack0x00000030 + 4);
      in_stack_00000030._4_2_ = 0x1e;
      break;
    case 6:
      in_stack_00000030._4_2_ = 0x11;
      supplier_0x140070b20(unaff_RBP + -0xf,(longlong)&stack0x00000030 + 4);
      in_stack_00000030._4_2_ = 0x22;
      supplier_0x140070b20(unaff_RBP + -0xf,(longlong)&stack0x00000030 + 4);
      in_stack_00000030._4_2_ = 0x2b;
      break;
    case 7:
      in_stack_00000030._4_2_ = 0x71;
      break;
    case 8:
      in_stack_00000030._4_2_ = 0x7a;
      break;
    case 9:
      in_stack_00000030._4_2_ = 0x30;
      break;
    case 10:
      in_stack_00000030._4_2_ = 0x42;
      supplier_0x140070b20(unaff_RBP + -0xf,(longlong)&stack0x00000030 + 4);
      in_stack_00000030._4_2_ = 0x43;
      break;
    case 0xb:
      in_stack_00000030._4_2_ = 0x15;
      break;
    case 0xc:
      in_stack_00000030._4_2_ = 0x59;
      supplier_0x140070b20(unaff_RBP + -0xf,(longlong)&stack0x00000030 + 4);
      in_stack_00000030._4_2_ = 0x81;
      break;
    case 0xe:
      puVar8 = (undefined4 *)supplier_0x140070440(&stack0x00000040);
      lVar5 = FUN_1400693f0(0x14251c138,*puVar8);
      if (((lVar5 == 0) || (*(longlong **)(lVar5 + 0x130) == (longlong *)0x0)) ||
         (lVar12 = **(longlong **)(lVar5 + 0x130), lVar12 == 0)) goto override_jmp_1409eb2c5_case_1;
      supplier_0x140070870(lVar12,&stack0x00000058);
      supplier_0x140070860(**(undefined8 **)(lVar5 + 0x130),unaff_RBP + -0xb);
      puVar9 = (undefined1 *)
               supplier_0x140070450(&stack0x00000058,&stack0x00000038,unaff_RBP + -0xb);
      cVar1 = supplier_0x140066de0(*puVar9,0);
      if (cVar1 == '\0') goto override_jmp_1409eb2c5_case_1;
      do {
        uVar10 = supplier_0x140070440(&stack0x00000058);
        supplier_0x140070b20(unaff_RBP + -0xf,uVar10);
        supplier_0x140070a60(&stack0x00000058);
        puVar9 = (undefined1 *)
                 supplier_0x140070450(&stack0x00000058,&stack0x00000038,unaff_RBP + -0xb);
        cVar1 = supplier_0x140066de0(*puVar9,0);
      } while (cVar1 != '\0');
      unaff_RBP[-0xc] = unaff_RBP[-0xc] + 4;
      in_stack_00000040 = in_stack_00000040 + 4;
      goto LAB_1409eb280;
    case 0xf:
      piVar6 = (int *)supplier_0x140070440(&stack0x00000040);
      if (*piVar6 == -1) goto override_jmp_1409eb2c5_case_1;
      puVar7 = (undefined2 *)supplier_0x140070440(&stack0x00000040);
      in_stack_00000060 = *puVar7;
      puVar7 = &stack0x00000060;
      goto LAB_1409eb4ae;
    }
    puVar7 = (undefined2 *)((longlong)&stack0x00000030 + 4);
LAB_1409eb4ae:
    supplier_0x140070b20(unaff_RBP + -0xf,puVar7);
  }
override_jmp_1409eb2c5_case_1:
  unaff_RBP[-0xc] = unaff_RBP[-0xc] + 4;
  in_stack_00000040 = in_stack_00000040 + 4;
  goto LAB_1409eb280;
LAB_1409eb4cc:
  in_stack_00000048 = in_stack_00000048 + 1;
  goto LAB_1409eafa0;
}
