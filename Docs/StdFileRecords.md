# STD File Records

Action rows are grouped by callback index. The callback determines whether the ordinal, auxiliary parameter, timing, progress, or flags have an established meaning. Entry payloads instead use combined command keys, preserving the actual encoded key even when two commands share a physical shape.

The catalog below records all 112 researched descriptors: 106 typed keys (104 shapes), four fixed-size opaque null/stub handlers, and two descriptors with no fixed extent. This is source field coverage, not a claim that every preserved span or runtime callback is understood. Unknown keys remain bounded opaque payloads. See [structured payload contracts](StdStructuredPayloads.md) for receipts, profile-sensitive fields, and schema 8 migration.

| Key | Native name | Loader size | Payload |
| --- | --- | --- | --- |
| `0x00030000` | UPSMOKE | `0x4C` | `StdUpsmokePayload` |
| `0x00030001` | UPCIRCLE | `0x44` | `StdUpcirclePayload` |
| `0x00030011` | UPCIRCLEEX | `0x58` | `StdUpcircleexPayload` |
| `0x00030002` | SPARC | `0x164` | `StdSparcPayload` |
| `0x00030003` | PUTMODEL | `0x194` | `StdPutModelPayload` |
| `0x00030004` | SET COMMAND | `0x1C` | `StdSetCommandPayload` |
| `0x00030005` | PUTMODEL EX | `0x1A8` | `StdPutmodelExPayload` |
| `0x00030006` | PUTITEM | `0x30` | `StdPutitemPayload` |
| `0x00030007` | DAMAGE SET | `0x14` | Fixed-size opaque null/stub |
| `0x00030008` | UPSMOKE EX | `0x16C` | `StdUpsmokeExPayload` |
| `0x00030009` | POLYBORD | `0x50` | `StdPolybordPayload` |
| `0x0003000A` | MOTION PAUSE | `0x18` | `StdMotionPausePayload` |
| `0x0003000B` | COLISION BOX | `0x38` | `StdCollisionBoxPayload` |
| `0x0003000C` | MOVE MODEL | `0x1A0` | `StdMoveModelPayload` |
| `0x0003000D` | HIT WEAPON | `0x174` | `StdHitWeaponPayload` |
| `0x0003000E` | FACECHANGE | `0x11C` | `StdFaceChangePayload` |
| `0x0003000F` | STAGE FADE | `0x28` | `StdStageFadePayload` |
| `0x00030010` | WEAPON CONT | `0x28` | `StdWeaponContPayload` |
| `0x00030012` | FADE MODEL | `0x90` | `StdFadeModelPayload` |
| `0x00030013` | TARGET MODEL | `0x7C` | `StdTargetModelPayload` |
| `0x00030014` | TARGET SPR | `0x14C` | `StdTargetSprPayload` |
| `0x00030015` | FLAIREWING | `0x174` | Fixed-size opaque null/stub |
| `0x00030016` | CHARA COLOR | `0x2C` | `StdCharaColorPayload` |
| `0x00030017` | POLYWALL | `0x84` | `StdPolywallPayload` |
| `0x00030018` | TEXCHANGE | `0x2C` | `StdTexchangePayload` |
| `0x00030019` | PUTCOPYMODEL | `0x58` | `StdPutCopyModelPayload` |
| `0x0003001A` | SMOKE | `0x15C` | `StdSmokePayload` |
| `0x0003001B` | TEXSCREEN | `0x128` | `StdTexscreenPayload` |
| `0x0003001C` | THUNDER | `0x174` | `StdThunderPayload` |
| `0x0003001D` | POINT LIGHT | `0x70` | `StdPointLightPayload` |
| `0x0003001E` | STAGE LIGHT | `0x70` | `StdStageLightPayload` |
| `0x0003001F` | MOTION CAMERA | `0x1C` | `StdMotionCameraPayload` |
| `0x00030020` | CHARA FADE | `0x20` | `StdCharaFadePayload` |
| `0x00030021` | RANBU HAICHI | `0x34` | `StdRanbuHaichiPayload` |
| `0x00030022` | STAGE COLOR | `0x1C` | `StdStageColorPayload` |
| `0x00030023` | ALLHIT | `0x1C` | `StdAllhitPayload` |
| `0x00030024` | CALL EFFECT | `0x20` | `StdCallEffectPayload` |
| `0x00030025` | DRAQMA HAND | `0x58` | `StdDraqmaHandPayload` |
| `0x00030026` | CHARA BREAK | `0x34` | `StdCharaBreakPayload` |
| `0x00030027` | SET PAUSE | `0x3C` | `StdSetPausePayload` |
| `0x00030028` | CHARASHADOW | `0x54` | `StdCharashadowPayload` |
| `0x00030029` | RANGEHIT | `0x28` | `StdRangehitPayload` |
| `0x0003002A` | SYSTEM CAMERA | `0x24` | `StdSystemCameraPayload` |
| `0x0003002B` | PAUSE RANGE | `0x2C` | `StdPauseRangePayload` |
| `0x0003002C` | CHARA PRESS | `0x44` | `StdCharaPressPayload` |
| `0x0003002D` | MODEL BIND | `0x2C` | `StdModelBindPayload` |
| `0x0003002E` | ICON CONTROLL | `0x20` | `StdIconControlPayload` |
| `0x0003002F` | UPSMOKE SP | `0x178` | `StdUpsmokeSpPayload` |
| `0x00030030` | SCREENSHOT | `0x30` | `StdScreenshotPayload` |
| `0x00030031` | CONE COLISION | `0x34` | `StdConeColisionPayload` |
| `0x00030032` | EFFECT WAIT | `0x14` | `StdEffectWaitPayload` |
| `0x00030033` | PARTICLE SPR | `0x15C` | `StdParticleSprPayload` |
| `0x00030034` | ZOOM SCREEN | `0x38` | `StdZoomScreenPayload` |
| `0x00030035` | DEBUG FRAME | `0x18` | `StdDebugFramePayload` |
| `0x00030036` | SE REQUEST | `0x2C` | `StdSeRequestPayload` |
| `0x00030037` | RANGE FADE | `0x28` | `StdRangeFadePayload` |
| `0x00030038` | OFFSET MOVE | `0x30` | `StdOffsetMovePayload` |
| `0x00030039` | TEXSCREENEX | `0x12C` | `StdTexscreenexPayload` |
| `0x0003003A` | MAGIC HAICHI | `0x28` | `StdMagicHaichiPayload` |
| `0x0003003B` | STREAM SET | `0x24` | `StdStreamSetPayload` |
| `0x0003003C` | DRAGONMOVE | `0x54` | `StdDragonmovePayload` |
| `0x0003003D` | TOKUSHUTAIKI | `0x18` | `StdTokushutaikiPayload` |
| `0x0003003E` | CAMERA EFFECT | `0x30` | `StdCameraEffectPayload` |
| `0x0003003F` | MOTION BIND | `0x2C` | `StdMotionBindPayload` |
| `0x00030040` | MOTION PAUSE2 | `0x18` | `StdMotionPause2Payload` |
| `0x00030041` | MLDLINK SET | `0x18` | Fixed-size opaque null/stub |
| `0x00030042` | SCREEN BULLER | `0x3C` | `StdScreenBullerPayload` |
| `0x00030043` | TEXCOPYMODEL | `0x58` | `StdTexcopymodelPayload` |
| `0x00030044` | ENVTEXFADE | `0x20` | `StdEnvtexfadePayload` |
| `0x00030045` | MOTION BIND+ | `0x3C` | `StdMotionBindPlusPayload` |
| `0x00030046` | SPARC MODEL | `0x164` | `StdSparcPayload` |
| `0x00030047` | CHARA UV | `0x20` | `StdCharaUvPayload` |
| `0x00030048` | PUTMODEL SP | `0x194` | `StdPutmodelSpPayload` |
| `0x00030049` | CALL CHARA | `0x1C` | `StdCallCharaPayload` |
| `0x0003004A` | UPSMOKE DX | `0x188` | `StdUpsmokeDxPayload` |
| `0x0003004B` | GATTAI HAICHI | `0x68` | `StdGattaiHaichiPayload` |
| `0x0003004C` | PARTS SWITCH | `0x1C` | `StdPartsSwitchPayload` |
| `0x0003004D` | CREW WAZA | `0x38` | `StdCrewWazaPayload` |
| `0x0003004E` | MOTION LOAD | `0x14` | Fixed-size opaque null/stub |
| `0x0003004F` | MAGIC HAICHI2 | `0x28` | `StdMagicHaichi2Payload` |
| `0x00030050` | SET PAUSE EX | `0x50` | `StdSetPauseExPayload` |
| `0x00030051` | STAGE LIGHT2 | `0x9C` | `StdStageLight2Payload` |
| `0x00030052` | DUPLIMOTION | `0x1C` | `StdDuplimotionPayload` |
| `0x00030053` | PUTMODEL- | `0x90` | `StdPutModelMinusPayload` |
| `0x00030054` | HIGH SHD | `0xA8` | `StdHighShadowPayload` |
| `0x00030055` | PUL PACK | `0x3C` | `StdPulPackPayload` |
| `0x00030056` | SCREEN EFF | `0x44` | `StdScreenEffPayload` |
| `0x00030057` | EXT CHARA | `0x2C` | `StdExtCharaPayload` |
| `0x00030058` | SYS CAMERA2 | `0x7C` | `StdSysCamera2Payload` |
| `0x00030059` | ALL FADE OUT | `0x18` | `StdAllFadeOutPayload` |
| `0x0003005A` | REVIVE STOP | `0x18` | `StdReviveStopPayload` |
| `0x0003005B` | END CODE | Unspecified | No fixed extent |
| `0x00050000` | (SAMPLE) | `0x24` | `StdSystemCameraPayload` |
| `0x00050001` | SET POS(FP) | `0x3C` | `StdSetPosFpPayload` |
| `0x00050002` | BOUND(FP) | `0x18` | `StdBoundFpPayload` |
| `0x00050003` | SET ANG1(FP) | `0x3C` | `StdSetAng1FpPayload` |
| `0x00050004` | SET ANG2(FP) | `0x3C` | `StdSetAng2FpPayload` |
| `0x00050005` | INIT POS(FP) | `0x3C` | `StdInitPosFpPayload` |
| `0x00050006` | PUB ANG(FP) | `0x3C` | `StdPubAngFpPayload` |
| `0x00050007` | FP ATTACK(FP) | `0x24` | `StdAttackFpPayload` |
| `0x00050008` | FP DROP(FP) | `0x18` | `StdDropFpPayload` |
| `0x00050009` | FP FLOAT(FP) | `0x14` | `StdFloatFpPayload` |
| `0x0005000A` | FP WAIT(FP) | `0x10` | `StdWaitFpPayload` |
| `0x0005000B` | FP DAMAGE(FP) | `0x14` | `StdDamageFpPayload` |
| `0x0005000C` | MOT PLAY(FP) | `0x18` | `StdMotPlayFpPayload` |
| `0x0005000D` | INIT DIR(FP) | `0x10` | `StdInitDirFpPayload` |
| `0x0005000E` | MOVING FAR ATC | `0x24` | `StdMovingFarAtcFpPayload` |
| `0x0005000F` | FP FADE(FP) | `0x18` | `StdFadeFpPayload` |
| `0x00050010` | PARTS BREAK | `0x20` | `StdPartsBreakFpPayload` |
| `0x00050011` | DIE PATTERN | `0x20` | `StdDiePatternFpPayload` |
| `0x00050012` | NOMDAMAGE(FP) | `0x10` | `StdNomdamageFpPayload` |
| `0x00050013` | END CODE | Unspecified | No fixed extent |

Type53 exposes its entire physical shape through `StdPutModelMinusPayload`. `StdType53Projector` separately retains unchanged-source provenance and qualified model-reference rules for its key, flags, signed delay, and mesh ordinal. See [effect-model source semantics](EffectModelSourceSemantics.md).
