/* Actual Ghidra decompilation; Steam	sphere-symbols	0x14076b790	0x14076c878	0x14076ca80 */

void FUN_14076b790(ushort param_1,longlong param_2,longlong param_3)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  char *pcVar3;
  undefined8 uVar4;
  undefined8 *puStackX_20;
  
  if (0x81 < param_1) goto LAB_14076c58c;
                    /* WARNING: Switch is manually overridden */
  switch(param_1) {
  case 0:
    puVar2 = (undefined8 *)FUN_1415530e0(0x20);
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0xf;
    *(undefined1 *)puVar2 = 0;
    puStackX_20 = puVar2;
    FUN_140070f00(puVar2,"NATURE",6);
    puVar1 = *(undefined8 **)(param_2 + 8);
    if (puVar1 == *(undefined8 **)(param_2 + 0x10)) {
      FUN_1400bc360(param_2,puVar1,&puStackX_20);
    }
    else {
      *puVar1 = puVar2;
      *(longlong *)(param_2 + 8) = *(longlong *)(param_2 + 8) + 8;
    }
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    pcVar3 = "FOOD";
    goto LAB_14076b83c;
  case 1:
    FUN_1400bcf10(param_2,"NATURE");
    pcVar3 = "PRIMITIVE";
    break;
  case 2:
  case 0x55:
  case 0x66:
    FUN_1400bcf10(param_2,"FLOWERY");
  default:
    pcVar3 = "THOUGHT";
    break;
  case 3:
    pcVar3 = "BALANCE";
    break;
  case 4:
    pcVar3 = "FLOWERY";
    break;
  case 5:
  case 0x21:
  case 0x59:
    pcVar3 = "NEW";
    break;
  case 6:
    FUN_1400bcf10(param_2,"UGLY");
  case 0x15:
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    uVar4 = 5;
    pcVar3 = "DEATH";
    goto LAB_14076b842;
  case 7:
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    uVar4 = 8;
    pcVar3 = "BOUNDARY";
    goto LAB_14076b842;
  case 8:
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    uVar4 = 9;
    pcVar3 = "NAME_CAVE";
    goto LAB_14076b842;
  case 9:
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    uVar4 = 7;
    pcVar3 = "VIOLENT";
    goto LAB_14076b93b;
  case 0xb:
  case 0x10:
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    uVar4 = 3;
    pcVar3 = "NEW";
    goto LAB_14076b842;
  case 0xc:
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    uVar4 = 7;
    pcVar3 = "AQUATIC";
    goto LAB_14076b842;
  case 0xd:
    puVar2 = (undefined8 *)FUN_1415530e0(0x20);
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0xf;
    *(undefined1 *)puVar2 = 0;
    puStackX_20 = puVar2;
    FUN_140070f00(puVar2,"PEACE",5);
    puVar1 = *(undefined8 **)(param_2 + 8);
    if (puVar1 == *(undefined8 **)(param_2 + 0x10)) {
      FUN_1400bc360(param_2,puVar1,&puStackX_20);
    }
    else {
      *puVar1 = puVar2;
      *(longlong *)(param_2 + 8) = *(longlong *)(param_2 + 8) + 8;
    }
  case 10:
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    pcVar3 = "GOOD";
    goto LAB_14076b83c;
  case 0xf:
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    uVar4 = 8;
    pcVar3 = "ARTIFICE";
    goto LAB_14076b842;
  case 0x11:
    puVar2 = (undefined8 *)FUN_1415530e0(0x20);
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0xf;
    *(undefined1 *)puVar2 = 0;
    puStackX_20 = puVar2;
    FUN_140070f00(puVar2,"FLOWERY",7);
    puVar1 = *(undefined8 **)(param_2 + 8);
    if (puVar1 == *(undefined8 **)(param_2 + 0x10)) {
      FUN_1400bc360(param_2,puVar1,&puStackX_20);
    }
    else {
      *puVar1 = puVar2;
      *(longlong *)(param_2 + 8) = *(longlong *)(param_2 + 8) + 8;
    }
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    uVar4 = 5;
    pcVar3 = "DANCE";
    goto LAB_14076b842;
  case 0x12:
  case 0x1b:
    puVar2 = (undefined8 *)FUN_1415530e0(0x20);
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0xf;
    *(undefined1 *)puVar2 = 0;
    puStackX_20 = puVar2;
    FUN_140070f00(puVar2,"MYSTERY",7);
    puVar1 = *(undefined8 **)(param_2 + 8);
    if (puVar1 == *(undefined8 **)(param_2 + 0x10)) {
      FUN_1400bc360(param_2,puVar1,&puStackX_20);
    }
    else {
      *puVar1 = puVar2;
      *(longlong *)(param_2 + 8) = *(longlong *)(param_2 + 8) + 8;
    }
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    uVar4 = 8;
    pcVar3 = "DARKNESS";
    goto LAB_14076b842;
  case 0x13:
    puVar2 = (undefined8 *)FUN_1415530e0(0x20);
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0xf;
    *(undefined1 *)puVar2 = 0;
    puStackX_20 = puVar2;
    FUN_140070f00(puVar2,"NEW",3);
    puVar1 = *(undefined8 **)(param_2 + 8);
    if (puVar1 == *(undefined8 **)(param_2 + 0x10)) {
      FUN_1400bc360(param_2,puVar1,&puStackX_20);
    }
    else {
      *puVar1 = puVar2;
      *(longlong *)(param_2 + 8) = *(longlong *)(param_2 + 8) + 8;
    }
    puVar2 = (undefined8 *)FUN_1415530e0(0x20);
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0xf;
    *(undefined1 *)puVar2 = 0;
    puStackX_20 = puVar2;
    FUN_140070f00(puVar2,"COLOR",5);
    puVar1 = *(undefined8 **)(param_2 + 8);
    if (puVar1 == *(undefined8 **)(param_2 + 0x10)) {
      FUN_1400bc360(param_2,puVar1,&puStackX_20);
    }
    else {
      *puVar1 = puVar2;
      *(longlong *)(param_2 + 8) = *(longlong *)(param_2 + 8) + 8;
    }
  case 0x14:
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    uVar4 = 5;
    pcVar3 = "LIGHT";
    goto LAB_14076b842;
  case 0x17:
    puVar2 = (undefined8 *)FUN_1415530e0(0x20);
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0xf;
    *(undefined1 *)puVar2 = 0;
    puStackX_20 = puVar2;
    FUN_140070f00(puVar2,"EVIL",4);
    puVar1 = *(undefined8 **)(param_2 + 8);
    if (puVar1 == *(undefined8 **)(param_2 + 0x10)) {
      FUN_1400bc360(param_2,puVar1,&puStackX_20);
    }
    else {
      *puVar1 = puVar2;
      *(longlong *)(param_2 + 8) = *(longlong *)(param_2 + 8) + 8;
    }
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    uVar4 = 4;
    pcVar3 = "UGLY";
LAB_14076b93b:
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1[2] = 0;
    puVar1[3] = 0xf;
    *(undefined1 *)puVar1 = 0;
    puStackX_20 = puVar1;
    FUN_140070f00(puVar1,pcVar3,uVar4);
    puVar2 = *(undefined8 **)(param_2 + 8);
    if (puVar2 == *(undefined8 **)(param_2 + 0x10)) {
      FUN_1400bc360(param_2,puVar2,&puStackX_20);
    }
    else {
      *puVar2 = puVar1;
      *(longlong *)(param_2 + 8) = *(longlong *)(param_2 + 8) + 8;
    }
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    pcVar3 = "WILD";
LAB_14076b83c:
    uVar4 = 4;
    goto LAB_14076b842;
  case 0x18:
    puVar2 = (undefined8 *)FUN_1415530e0(0x20);
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0xf;
    *(undefined1 *)puVar2 = 0;
    puStackX_20 = puVar2;
    FUN_140070f00(puVar2,"LEADER",6);
    puVar1 = *(undefined8 **)(param_2 + 8);
    if (puVar1 == *(undefined8 **)(param_2 + 0x10)) {
      FUN_1400bc360(param_2,puVar1,&puStackX_20);
    }
    else {
      *puVar1 = puVar2;
      *(longlong *)(param_2 + 8) = *(longlong *)(param_2 + 8) + 8;
    }
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    uVar4 = 5;
    pcVar3 = "ORDER";
    goto LAB_14076b842;
  case 0x19:
    puVar2 = (undefined8 *)FUN_1415530e0(0x20);
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0xf;
    *(undefined1 *)puVar2 = 0;
    puStackX_20 = puVar2;
    FUN_140070f00(puVar2,"DEATH",5);
    puVar1 = *(undefined8 **)(param_2 + 8);
    if (puVar1 == *(undefined8 **)(param_2 + 0x10)) {
      FUN_1400bc360(param_2,puVar1,&puStackX_20);
    }
    else {
      *puVar1 = puVar2;
      *(longlong *)(param_2 + 8) = *(longlong *)(param_2 + 8) + 8;
    }
  case 0x16:
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    pcVar3 = "UGLY";
    goto LAB_14076b83c;
  case 0x1a:
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    uVar4 = 7;
    pcVar3 = "MYSTERY";
    goto LAB_14076b842;
  case 0x1c:
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    uVar4 = 6;
    pcVar3 = "LEADER";
    goto LAB_14076b842;
  case 0x1d:
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    uVar4 = 5;
    pcVar3 = "EARTH";
    goto LAB_14076b842;
  case 0x1e:
    puVar2 = (undefined8 *)FUN_1415530e0(0x20);
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0xf;
    *(undefined1 *)puVar2 = 0;
    puStackX_20 = puVar2;
    FUN_140070f00(puVar2,"FAMILY",6);
    puVar1 = *(undefined8 **)(param_2 + 8);
    if (puVar1 == *(undefined8 **)(param_2 + 0x10)) {
      FUN_1400bc360(param_2,puVar1,&puStackX_20);
    }
    else {
      *puVar1 = puVar2;
      *(longlong *)(param_2 + 8) = *(longlong *)(param_2 + 8) + 8;
    }
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    uVar4 = 8;
    pcVar3 = "DOMESTIC";
LAB_14076b842:
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1[2] = 0;
    puVar1[3] = 0xf;
    *(undefined1 *)puVar1 = 0;
    puStackX_20 = puVar1;
    FUN_140070f00(puVar1,pcVar3,uVar4);
    puVar2 = *(undefined8 **)(param_2 + 8);
    if (puVar2 == *(undefined8 **)(param_2 + 0x10)) {
      FUN_1400bc360(param_2,puVar2,&puStackX_20);
    }
    else {
      *puVar2 = puVar1;
      *(longlong *)(param_2 + 8) = *(longlong *)(param_2 + 8) + 8;
    }
    goto LAB_14076c58c;
  case 0x1f:
    puVar2 = (undefined8 *)FUN_1415530e0(0x20);
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0xf;
    *(undefined1 *)puVar2 = 0;
    puStackX_20 = puVar2;
    FUN_140070f00(puVar2,"LEADER",6);
    puVar1 = *(undefined8 **)(param_2 + 8);
    if (puVar1 == *(undefined8 **)(param_2 + 0x10)) {
      FUN_1400bc360(param_2,puVar1,&puStackX_20);
    }
    else {
      *puVar1 = puVar2;
      *(longlong *)(param_2 + 8) = *(longlong *)(param_2 + 8) + 8;
    }
  case 0xe:
    puVar1 = (undefined8 *)FUN_1415530e0(0x20);
    uVar4 = 9;
    pcVar3 = "ASSERTIVE";
    goto LAB_14076b842;
  case 0x20:
    FUN_1400bcf10(param_2,"MYSTERY");
    pcVar3 = "MYTHIC";
    break;
  case 0x22:
    FUN_1400bcf10(param_2,"FESTIVAL");
    pcVar3 = "DOMESTIC";
    break;
  case 0x23:
    pcVar3 = "FIRE";
    break;
  case 0x24:
  case 0x25:
    FUN_1400bcf10(param_2,"NATURE");
  case 0x5c:
  case 0x7b:
    pcVar3 = "AQUATIC";
    break;
  case 0x26:
    FUN_1400bcf10(param_2,"FOOD");
    FUN_1400bcf10(param_3,"SUBORDINATE");
    FUN_1400bcf10(param_3,"NEGATIVE");
    FUN_1400bcf10(param_3,"UGLY");
    FUN_1400bcf10(param_3,"NEGATOR");
    FUN_1400bcf10(param_3,"EVIL");
    FUN_1400bcf10(param_3,"DEATH");
    FUN_1400bcf10(param_3,"VIOLENT");
    return;
  case 0x29:
    pcVar3 = "FREEDOM";
    break;
  case 0x2a:
    FUN_1400bcf10(param_2,"GAMES");
    FUN_1400bcf10(param_2,"LUCK");
  case 0x7c:
    pcVar3 = "WEALTH";
    break;
  case 0x2b:
    pcVar3 = "GAMES";
    break;
  case 0x2e:
    FUN_1400bcf10(param_2,"PEACE");
  case 0x27:
  case 0x2c:
  case 0x2d:
    pcVar3 = "GOOD";
    break;
  case 0x2f:
    FUN_1400bcf10(param_2,"PEACE");
    FUN_1400bcf10(param_2,"DOMESTIC");
    pcVar3 = "GOOD";
    break;
  case 0x30:
    FUN_1400bcf10(param_2,"NATURE");
    FUN_1400bcf10(param_2,"PRIMITIVE");
    pcVar3 = "WILD";
    break;
  case 0x32:
    FUN_1400bcf10(param_2,"EVIL");
    pcVar3 = "SUBORDINATE";
    break;
  case 0x33:
    FUN_1400bcf10(param_2,"COLOR");
  case 0x42:
  case 0x43:
    pcVar3 = "EARTH";
    break;
  case 0x34:
  case 0x3d:
    FUN_1400bcf10(param_2,"PROTECT");
    pcVar3 = "GOOD";
    break;
  case 0x35:
    FUN_1400bcf10(param_2,"DOMESTIC");
    pcVar3 = "ARTIFICE";
    break;
  case 0x36:
    FUN_1400bcf10(param_2,"AQUATIC");
    pcVar3 = "NAME_LAKE";
    break;
  case 0x37:
    FUN_1400bcf10(param_2,"PROTECT");
    FUN_1400bcf10(param_2,"RESTRAIN");
  case 0x50:
    pcVar3 = "ORDER";
    break;
  case 0x38:
  case 0x6c:
  case 0x72:
    FUN_1400bcf10(param_2,"EVIL");
  case 0x45:
  case 0x5e:
  case 0x74:
    pcVar3 = "MYSTERY";
    break;
  case 0x39:
    FUN_1400bcf10(param_2,"COLOR");
    pcVar3 = "LIGHT";
    break;
  case 0x3a:
    FUN_1400bcf10(param_2,"ASSERTIVE");
    FUN_1400bcf10(param_2,"WILD");
    pcVar3 = "LIGHT";
    break;
  case 0x3b:
    pcVar3 = "OLD";
    break;
  case 0x3c:
  case 0x40:
    FUN_1400bcf10(param_2,"FLOWERY");
    pcVar3 = "ROMANTIC";
    break;
  case 0x3e:
    pcVar3 = "LUCK";
    break;
  case 0x3f:
    FUN_1400bcf10(param_2,"PRIMITIVE");
    pcVar3 = "ROMANTIC";
    break;
  case 0x41:
    FUN_1400bcf10(param_2,"GOOD");
  case 0x28:
  case 0x5f:
    pcVar3 = "PROTECT";
    break;
  case 0x44:
    pcVar3 = "NEGATIVE";
    break;
  case 0x46:
    FUN_1400bcf10(param_2,"MYSTERY");
    FUN_1400bcf10(param_2,"DARKNESS");
    pcVar3 = "LIGHT";
    break;
  case 0x47:
    FUN_1400bcf10(param_2,"NAME_MOUNTAINS");
    pcVar3 = "EARTH";
    break;
  case 0x48:
    FUN_1400bcf10(param_2,"PRIMITIVE");
    pcVar3 = "UGLY";
    break;
  case 0x49:
    FUN_1400bcf10(param_2,"EVIL");
  case 0x6a:
    pcVar3 = "DEATH";
    break;
  case 0x4a:
    FUN_1400bcf10(param_2,"FLOWERY");
    FUN_1400bcf10(param_2,"MUSIC");
    pcVar3 = "SILENCE";
    param_2 = param_3;
    break;
  case 0x4b:
  case 0x54:
  case 0x62:
    pcVar3 = "NATURE";
    break;
  case 0x4d:
    FUN_1400bcf10(param_2,"EVIL");
    FUN_1400bcf10(param_2,"VIOLENT");
    FUN_1400bcf10(param_2,"UGLY");
    FUN_1400bcf10(param_2,"DEATH");
  case 0x76:
    FUN_1400bcf10(param_2,"MYSTERY");
  case 0x4c:
    pcVar3 = "DARKNESS";
    break;
  case 0x4e:
    FUN_1400bcf10(param_2,"ORDER");
    pcVar3 = "PROTECT";
    break;
  case 0x4f:
    FUN_1400bcf10(param_2,"AQUATIC");
  case 0x60:
    pcVar3 = "NAME_OCEAN";
    break;
  case 0x51:
    FUN_1400bcf10(param_2,"FLOWERY");
    pcVar3 = "COLOR";
    break;
  case 0x52:
    pcVar3 = "PEACE";
    break;
  case 0x53:
  case 0x69:
    goto override_jmp_14076b7ce_case_74;
  case 0x56:
    FUN_1400bcf10(param_2,"NEW");
    pcVar3 = "ROMANTIC";
    break;
  case 0x57:
    FUN_1400bcf10(param_2,"SKY");
    pcVar3 = "AQUATIC";
    break;
  case 0x58:
    FUN_1400bcf10(param_2,"COLOR");
  case 100:
  case 0x7d:
    pcVar3 = "SKY";
    break;
  case 0x5a:
    FUN_1400bcf10(param_2,"GOOD");
    FUN_1400bcf10(param_2,"WILD");
    pcVar3 = "FESTIVAL";
    break;
  case 0x5b:
    pcVar3 = "VIOLENT";
    break;
  case 99:
    FUN_1400bcf10(param_2,"PEACE");
    FUN_1400bcf10(param_2,"SILENCE");
    pcVar3 = "MUSIC";
    param_2 = param_3;
    break;
  case 0x65:
    FUN_1400bcf10(param_2,"FLOWERY");
    pcVar3 = "MUSIC";
    break;
  case 0x67:
    FUN_1400bcf10(param_2,"MYSTERY");
    pcVar3 = "SKY";
    break;
  case 0x68:
  case 0x6e:
    FUN_1400bcf10(param_2,"ASSERTIVE");
    FUN_1400bcf10(param_2,"WILD");
    pcVar3 = "SKY";
    break;
  case 0x6b:
    FUN_1400bcf10(param_2,"ASSERTIVE");
    FUN_1400bcf10(param_2,"LIGHT");
    pcVar3 = "SKY";
    break;
  case 0x6d:
    FUN_1400bcf10(param_2,"SUBORDINATE");
  case 0x5d:
    pcVar3 = "LEADER";
    break;
  case 0x6f:
    pcVar3 = "EVIL";
    break;
  case 0x70:
  case 0x71:
    FUN_1400bcf10(param_2,"TRADE");
    pcVar3 = "TRAVEL";
    break;
  case 0x73:
    FUN_1400bcf10(param_2,"NATURE");
    pcVar3 = "NAME_FOREST";
    break;
  case 0x75:
    FUN_1400bcf10(param_2,"TRUTH");
    pcVar3 = "GOOD";
    break;
  case 0x77:
    pcVar3 = "VIOLENT";
    goto LAB_14076c575;
  case 0x79:
    FUN_1400bcf10(param_2,"FIRE");
    pcVar3 = "NAME_VOLCANO";
    break;
  case 0x7a:
    FUN_1400bcf10(param_2,"VIOLENT");
  case 0x78:
    pcVar3 = "LEADER";
    goto LAB_14076c575;
  case 0x7e:
    FUN_1400bcf10(param_2,"SKY");
    FUN_1400bcf10(param_2,"ASSERTIVE");
    pcVar3 = "WILD";
    break;
  case 0x81:
    pcVar3 = "NEW";
LAB_14076c575:
    FUN_1400bcf10(param_2,pcVar3);
override_jmp_14076b7ce_case_74:
    pcVar3 = "ASSERTIVE";
  }
  FUN_1400bcf10(param_2,pcVar3);
LAB_14076c58c:
  puVar2 = (undefined8 *)FUN_1415530e0(0x20);
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0xf;
  *(undefined1 *)puVar2 = 0;
  puStackX_20 = puVar2;
  FUN_140070f00(puVar2,"DOMESTIC",8);
  puVar1 = *(undefined8 **)(param_3 + 8);
  if (puVar1 == *(undefined8 **)(param_3 + 0x10)) {
    FUN_1400bc360(param_3,puVar1,&puStackX_20);
  }
  else {
    *puVar1 = puVar2;
    *(longlong *)(param_3 + 8) = *(longlong *)(param_3 + 8) + 8;
  }
  puVar2 = (undefined8 *)FUN_1415530e0(0x20);
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0xf;
  *(undefined1 *)puVar2 = 0;
  puStackX_20 = puVar2;
  FUN_140070f00(puVar2,"SUBORDINATE",0xb);
  puVar1 = *(undefined8 **)(param_3 + 8);
  if (puVar1 == *(undefined8 **)(param_3 + 0x10)) {
    FUN_1400bc360(param_3,puVar1,&puStackX_20);
  }
  else {
    *puVar1 = puVar2;
    *(longlong *)(param_3 + 8) = *(longlong *)(param_3 + 8) + 8;
  }
  puVar2 = (undefined8 *)FUN_1415530e0(0x20);
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0xf;
  *(undefined1 *)puVar2 = 0;
  puStackX_20 = puVar2;
  FUN_140070f00(puVar2,"NEGATIVE",8);
  puVar1 = *(undefined8 **)(param_3 + 8);
  if (puVar1 == *(undefined8 **)(param_3 + 0x10)) {
    FUN_1400bc360(param_3,puVar1,&puStackX_20);
  }
  else {
    *puVar1 = puVar2;
    *(longlong *)(param_3 + 8) = *(longlong *)(param_3 + 8) + 8;
  }
  puVar2 = (undefined8 *)FUN_1415530e0(0x20);
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0xf;
  *(undefined1 *)puVar2 = 0;
  puStackX_20 = puVar2;
  FUN_140070f00(puVar2,"UGLY",4);
  puVar1 = *(undefined8 **)(param_3 + 8);
  if (puVar1 == *(undefined8 **)(param_3 + 0x10)) {
    FUN_1400bc360(param_3,puVar1,&puStackX_20);
  }
  else {
    *puVar1 = puVar2;
    *(longlong *)(param_3 + 8) = *(longlong *)(param_3 + 8) + 8;
  }
  puVar2 = (undefined8 *)FUN_1415530e0(0x20);
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0xf;
  *(undefined1 *)puVar2 = 0;
  puStackX_20 = puVar2;
  FUN_140070f00(puVar2,"NEGATOR",7);
  puVar1 = *(undefined8 **)(param_3 + 8);
  if (puVar1 == *(undefined8 **)(param_3 + 0x10)) {
    FUN_1400bc360(param_3,puVar1,&puStackX_20);
  }
  else {
    *puVar1 = puVar2;
    *(longlong *)(param_3 + 8) = *(longlong *)(param_3 + 8) + 8;
  }
  puVar2 = (undefined8 *)FUN_1415530e0(0x20);
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0xf;
  *(undefined1 *)puVar2 = 0;
  puStackX_20 = puVar2;
  FUN_140070f00(puVar2,"EVIL",4);
  puVar1 = *(undefined8 **)(param_3 + 8);
  if (puVar1 == *(undefined8 **)(param_3 + 0x10)) {
    FUN_1400bc360(param_3,puVar1,&puStackX_20);
  }
  else {
    *puVar1 = puVar2;
    *(longlong *)(param_3 + 8) = *(longlong *)(param_3 + 8) + 8;
  }
  puVar2 = (undefined8 *)FUN_1415530e0(0x20);
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0xf;
  *(undefined1 *)puVar2 = 0;
  puStackX_20 = puVar2;
  FUN_140070f00(puVar2,"DEATH",5);
  puVar1 = *(undefined8 **)(param_3 + 8);
  if (puVar1 == *(undefined8 **)(param_3 + 0x10)) {
    FUN_1400bc360(param_3,puVar1,&puStackX_20);
  }
  else {
    *puVar1 = puVar2;
    *(longlong *)(param_3 + 8) = *(longlong *)(param_3 + 8) + 8;
  }
  puVar2 = (undefined8 *)FUN_1415530e0(0x20);
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0xf;
  *(undefined1 *)puVar2 = 0;
  puStackX_20 = puVar2;
  FUN_140070f00(puVar2,"VIOLENT",7);
  puVar1 = *(undefined8 **)(param_3 + 8);
  if (puVar1 == *(undefined8 **)(param_3 + 0x10)) {
    FUN_1400bc360(param_3,puVar1,&puStackX_20);
  }
  else {
    *puVar1 = puVar2;
    *(longlong *)(param_3 + 8) = *(longlong *)(param_3 + 8) + 8;
  }
  return;
}
