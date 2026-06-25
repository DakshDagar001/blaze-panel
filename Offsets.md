# OB54 Offsets — BlazeXiters
# Source: OB54 MAX DUMP.cs (Assembly-CSharp.dll)
# Architecture: ARM64

---

## Original Offsets (Preserved)
```
initbase = 0xA986E9C;
GameFacade = 0xB4C41A0;
GameFacade_P2 = 0xB8;
BaseGame_Match = 0x90;
BaseGame_Timer = 0x20;
Match_PlayerDict = 0x0;
Match_LocalPlayer = 0x0;
Dict_Entries = 0x18;
Dict_Count = 0x20;
Dict_ArrayHeader = 0x20;
Dict_EntryStride = 0x18;
Dict_EntryValue = 0x10;
Player_Rotation = 0x0;
Player_HeadTF = 0x0;
Player_FootTF = 0x0;
Player_Camera = 0x0;
Player_IsFiring = 0x0;
Player_HP = 0x70;
Player_IsDead = 0x0;
Player_Avatar = 0x0;
Player_HedColider = 0x0;
Player_ColWrite = 0x0;
Player_DeathInfo = 0x2290;
Player_IsBot = 0x440;
Player_Name = 0x438;
Avatar_Uma = 0x0;
Uma_Visible = 0x101;
Uma_Data = 0x28;
UmaData_Skip = 0x81;
Camera_Follow = 0x0;
Camera_IntPtr = 0x10;
Camera_Matrix = 0x100;
HP_List = 0x10;
HP_Entry = 0x20;
HP_Value = 0x18;
```

---

## OB54 AttackableEntity — COW.GamePlay.AttackableEntity
### Fields
| Name | Offset | Type |
|------|--------|------|
| IsDead (PIKCADEGMOH) | 0x7C | Boolean |
| LockedAimingCollider | 0x80 | Collider |

### Methods
| Name | RVA | Description |
|------|-----|-------------|
| get_IsDead | 0x703A028 | Check if entity is dead |
| set_IsDead | 0x703A070 | Set dead state |
| GetAttackableCenterWS | 0x703A0F8 | World-space center position |
| GetAttackableRadius | 0x703A15C | Hitbox radius |
| GetHitDamagePos | 0x703A1B0 | Damage position |
| NeedAssist | 0x703A21C | Needs assist check |
| CanAssistByWeapon | 0x703A26C | Can weapon assist |
| IsSameTeamWithPlayerID | 0x703A2D0 | Team comparison |
| get_LockedAimingCollider | 0x703A354 | Aim-locked collider |
| set_LockedAimingCollider | 0x703A35C | Set aim-locked collider |
| TakeDamage | 0x703A364 | Apply damage |
| TakeHealing | 0x703A3E8 | Apply healing |
| IsVisible | 0x703A450 | Visibility check |
| IsStreamerVisible | 0x703A548 | Streamer visibility |
| get_CanBeLockedByAimAssist | 0x703A9C8 | Aim assist lockable |

---

## OB54 Player — COW.GamePlay.Player
### Key Fields
| Name | Offset | Type | Notes |
|------|--------|------|-------|
| IsFrozenKnockDown | 0xA8 | Boolean | |
| JumpCount | 0x1F4 | Int32 | |
| PhysicalCCT | 0x200 | PhysicalCCT | Character controller |
| isInZeppelin | 0x284 | Boolean | In plane flag |
| UseAimForwardAsForward | 0x2C4 | Boolean | Aim direction |
| MainCameraTransform | 0x388 | Transform | Camera transform ref |
| IsCadet | 0x3A0 | Boolean | Cadet/new player flag |
| PlayerID (BMIGBNMBAJH) | 0x3A8 | BHGGAEEHJCO | PlayerID struct |
| TeamModeID | 0x3D4 | UInt32 | Team mode identifier |
| KillerPlayerID | 0x3E0 | BHGGAEEHJCO | |
| OriginalNickName | 0x438 | String | Player name |
| IsClientBot | 0x440 | Boolean | Bot check |
| InventoryMap3P | 0x220 | LazyDictionary | Third person inventory |
| m_GetInVehicle | 0x498 | Boolean | Vehicle state |
| Speed | 0x500 | Single | Movement speed |
| m_AimAssist | 0x5D8 | AimAssist | Aim assist component |
| m_AimAssistForIceWall | 0x5E0 | AimAssist | IceWall aim assist |
| FollowCamera (OHEPMNHMJMK) | 0x630 | FollowCamera | Follow camera ref |
| ITransformNode Head (GOLAIKOPNJK) | 0x638 | ITransformNode | Head bone node |
| ITransformNode Neck (PEMOFNFCLFB) | 0x640 | ITransformNode | Neck bone node |
| ITransformNode Chest (DIDHPFKMJJE) | 0x648 | ITransformNode | Chest bone node |
| ITransformNode Hips (KAKOKIHEPCF) | 0x650 | ITransformNode | Hips bone node |
| ITransformNode LeftArm (GCEICMOOFIA) | 0x658 | ITransformNode | Left arm bone |
| ITransformNode LeftForeArm (CLOEKEADCHD) | 0x660 | ITransformNode | Left forearm bone |
| ITransformNode RightArm (KNFKIDHJCCO) | 0x668 | ITransformNode | Right arm bone |
| ITransformNode RightForeArm (HNFBCFKKCJP) | 0x670 | ITransformNode | Right forearm bone |
| ITransformNode LeftUpLeg (BOHFCEHMJBD) | 0x678 | ITransformNode | Left upper leg |
| ITransformNode LeftLeg (BIPBNNIFCNO) | 0x680 | ITransformNode | Left leg bone |
| ITransformNode RightUpLeg (JLLMBADGKJP) | 0x688 | ITransformNode | Right upper leg |
| ITransformNode RightLeg (INHGPBHOKPF) | 0x690 | ITransformNode | Right leg bone |
| ITransformNode Spine (OEHAGFIGILO) | 0x698 | ITransformNode | Spine bone |
| Transform Root (OKOLMFJKGEC) | 0x6A0 | Transform | Root transform |
| ITransformNode 14 (NBHOEOOCIIG) | 0x6A8 | ITransformNode | Bone 14 |
| ITransformNode 15 (OEJFBHIIBBG) | 0x6B0 | ITransformNode | Bone 15 |
| ITransformNode 16 (DIHJDDNIJHP) | 0x6B8 | ITransformNode | Bone 16 |
| ITransformNode 17 (PNPBBNDANEM) | 0x6C0 | ITransformNode | Bone 17 |
| ITransformNode 18 (KMIANNCLNOJ) | 0x6C8 | ITransformNode | Bone 18 |
| ITransformNode 19 (KNBJLEHOPIL) | 0x6D0 | ITransformNode | Bone 19 |
| Collider (NFDNMIOPILM) | 0x6D8 | Collider | Main body collider |
| PlayerAttributes (KDJHNBAECLM) | 0x708 | PlayerAttributes | |
| AvatarManager (KPMDIPJINJO) | 0x710 | AvatarManager | |
| IsSkillActive | 0xA78 | Boolean | |
| m_TransformObject | 0x11E8 | GameObject | |

### Methods
| Name | RVA | Description |
|------|-----|-------------|
| GetRuntimeMainCameraTransform | 0x7078D1C | Get camera transform |
| GetAttackableCenterWS | 0x7078E4C | Override: world center |
| GetAttackableRadius | 0x7079534 | Override: hitbox radius |
| get_UserID | 0x7079668 | User ID |
| GetShowUserID | 0x70796B0 | Display user ID |
| get_PlayerID | 0x7050F4C | Player ID struct |
| get_ServiceGroupID | 0x7079804 | Service group |
| get_TeamIndex | 0x7079998 | Team index |
| set_TeamIndex | 0x70799A0 | Set team |
| get_KillerPlayerID | 0x70799BC | Killer player |
| get_GroupName | 0x70799E8 | Clan/group name |
| get_NickName | 0x7079AE4 | Nickname |
| get_FixedNickNameWithAlias | 0x7079B90 | Display name |
| get_IsSamoAI | 0x7079774 | Is SAMO AI (bot) check |
| get_IsDoingAction | 0x707A1C0 | Doing action check |
| get_HasVest | 0x707A354 | Has vest equipped |
| get_HasHelmet | 0x707A424 | Has helmet equipped |
| get_CharacterController | 0x707A5F4 | CharacterController |
| get_IsReady | 0x707A69C | Ready check |
| set_IsReady | 0x707A654 | Set ready |

---

## OB54 UMAData — UMA.UMAData : MonoBehaviour
### Key Fields
| Name | Offset | Type |
|------|--------|------|
| umaData (in UMAAvatarBase) | 0x28 | UMAData |
| skeleton (in UMAData) | 0x138 | UMASkeleton |
| m_umaData (in renderer) | 0x38 | UMAData |
| boneInfo | 0x18 | SkeletonBone[] |

---

## OB54 Bones / Skeleton
### ITransformNode Bone Map (Player offsets)
| Bone | HitPart Enum | Player Field Offset |
|------|-------------|---------------------|
| Head | 0 | 0x638 |
| Neck | 1 | 0x640 |
| Chest | 2 | 0x648 |
| Hips | 3 | 0x650 |
| LeftArm | 4 | 0x658 |
| LeftForeArm | 5 | 0x660 |
| RightArm | 6 | 0x668 |
| RightForeArm | 7 | 0x670 |
| LeftUpLeg | 8 | 0x678 |
| LeftLeg | 9 | 0x680 |
| RightUpLeg | 10 | 0x688 |
| RightLeg | 11 | 0x690 |
| Spine | — | 0x698 |
| Root | — | 0x6A0 |

---

## OB54 Aimbot / AimAssist
### Player AimAssist Fields
| Name | Offset | Notes |
|------|--------|-------|
| m_AimAssist | 0x5D8 | Main aim assist |
| m_AimAssistForIceWall | 0x5E0 | IceWall aim assist |
| AimAssistDistance | 0x28 | Distance field |
| AimAssistCenterOffset | 0x2C | Center offset field |

---

## OB54 Guest / Account — Brutal Guest
### Methods (from previous dump, verify if still present)
| Name | OB53 RVA | Notes |
|------|----------|-------|
| OnBtnGuestLogin | 0x4EC4210 | Guest login button |
| ProcessGuestRestore | 0x4EC431C | Guest restore |
| GuestLogin | 0x4EC45E8 | Guest login |
| OnConfirmDeleteGuest | 0x431E04C | Delete guest account |
| AutoLogin | 0x4EC3AA8 | Auto login |

---

## OB54 Anti-Ban / Anti-Cheat
### InitBase
- **initbase = 0xA986E9C** — This is the il2cpp initialization base used for anti-ban patching.
- Hook at initbase to NOP or skip anti-cheat initialization calls.
- Patch `il2cpp_init` return to bypass TEA/ACE Shield calls.

### Anti-Detection Strategy
1. **Hook eglSwapBuffers** (already done) — Overlay via EGL hook.
2. **Randomize hook timing** — Don't call every frame at fixed intervals.
3. **Obfuscate strings** — Use OBFUSCATE macro for all constant strings.
4. **Hide from /proc/self/maps** — Rename library to look like a system lib.
5. **Bypass ptrace detection** — Hook ptrace to return 0.
6. **Memory cloaking** — After reading game memory, restore original protection.

---

## OB54 Crosshair Controller — UIHudCrosshairsController
### Field from UIInGameScene
| Name | Offset | Type |
|------|--------|------|
| m_CrossHairCtrl | 0x6A8 | UIHudCrosshairsController |
| m_CrosshairOBCtrl | 0x6B0 | UIHudCrosshairsOBController |

---

## OB54 DamageInfo — GLLLEDKLLDA (was ELMGJKHIIAA)
### Fields
| Name | Offset | Type |
|------|--------|------|
| DamageValue | 0x10 | Single |
| DamageType | 0x14 | Int32 |
| AttackerPlayerID | 0x28 | BHGGAEEHJCO |
| WeaponRef | 0x40 | Object |
| WeaponDataID | 0x48 | UInt32 |
| HitPosition | 0x4C | Vector3 |
| HitDirection | 0x58 | Vector3 |
| HitNormal | 0x64 | Vector3 |
| HitPartFlags | 0x70 | Int16 |
| IsHeadshot | 0x72 | Boolean |
| ExtraParam | 0x74 | Int32 |

---

## OB54 Camera
### FollowCamera in Player
| Name | Offset | Type |
|------|--------|------|
| FollowCamera | 0x630 | FollowCamera |
| m_FollowCamera (in FollowCamera class) | 0xB8 | Camera |
| m_mainCamera (in scene) | 0x30 | Camera |

---

## OB54 Misc
### HP Field
| Name | Offset | Source |
|------|--------|--------|
| m_HP | 0xA4 | Found at dump line 7762 |

### Player Visibility Flags
| Const | Purpose |
|-------|---------|
| ISVISIBLE_CAMERA | Camera visibility |
| ISVISIBLE_ALIVE | Alive visibility |
| ISVISIBLE_SKILL | Skill visibility |


constexpr uintptr_t GameFacade = 0xB4C41A0;
constexpr uintptr_t GameFacade_P2 = 0xB8;
constexpr uintptr_t BaseGame_Match = 0x90;
constexpr uintptr_t BaseGame_Timer = 0x20;
constexpr uintptr_t Match_PlayerDict = 0x0;
constexpr uintptr_t Match_LocalPlayer = 0x0;
constexpr uintptr_t Dict_Entries = 0x18;
constexpr uintptr_t Dict_Count = 0x20;
constexpr uintptr_t Dict_ArrayHeader = 0x20;
constexpr uintptr_t Dict_EntryStride = 0x18;
constexpr uintptr_t Dict_EntryValue = 0x10;
constexpr uintptr_t Player_Rotation = 0x0;
constexpr uintptr_t Player_HeadTF = 0x0;
constexpr uintptr_t Player_FootTF = 0x0;
constexpr uintptr_t Player_Camera = 0x0;
constexpr uintptr_t Player_IsFiring = 0x0;
constexpr uintptr_t Player_HP = 0x70;
constexpr uintptr_t Player_IsDead = 0x0;
constexpr uintptr_t Player_Avatar = 0x0;
constexpr uintptr_t Player_HedColider = 0x0;
constexpr uintptr_t Player_ColWrite = 0x0;
constexpr uintptr_t Player_DeathInfo = 0x2290;
constexpr uintptr_t Player_IsBot = 0x440;
constexpr uintptr_t Player_Name = 0x438;
constexpr uintptr_t Avatar_Uma = 0x0;
constexpr uintptr_t Uma_Visible = 0x101;
constexpr uintptr_t Uma_Data = 0x28;
constexpr uintptr_t UmaData_Skip = 0x81;
constexpr uintptr_t Camera_Follow = 0x0;
constexpr uintptr_t Camera_IntPtr = 0x10;
constexpr uintptr_t Camera_Matrix = 0x100;
constexpr uintptr_t HP_List = 0x10;
constexpr uintptr_t HP_Entry = 0x20;
constexpr uintptr_t HP_Value = 0x18;