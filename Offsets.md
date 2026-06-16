# 🔥 OB53 Max 64Bit — Offsets & Functions Reference
### Dump: `Max 64Bit OB53 Dump.cs` | Architecture: ARM64 | Image: `Assembly-CSharp.dll`

> **⚠️ DISCLAIMER**: This document is for **educational purposes only** — for learning reverse engineering on your own game.

---

## 📌 Table of Contents
1. [Core Entity Classes](#1-core-entity-classes)
2. [Player Class — Fields & Properties](#2-player-class--fields--properties)
3. [HitPart Enum (Headshot / Body Targeting)](#3-hitpart-enum-headshot--body-targeting)
4. [Aimbot / Aim Assist Related](#4-aimbot--aim-assist-related)
5. [Drag Headshot / Crosshair Controller](#5-drag-headshot--crosshair-controller)
6. [ESP — Name, Box, Lines, Distance](#6-esp--name-box-lines-distance)
7. [Camera & World-to-Screen](#7-camera--world-to-screen)
8. [Damage System (DamageInfo)](#8-damage-system-damageinfo)
9. [Weapon Dynamic Info](#9-weapon-dynamic-info)
10. [Fog / Visibility Control](#10-fog--visibility-control)
11. [Sensitivity & Camera Control](#11-sensitivity--camera-control)
12. [Guest Reset / Account Functions](#12-guest-reset--account-functions)
13. [Teleport / SafeZone](#13-teleport--safezone)
14. [Useful Property IDs (PROP_ID)](#14-useful-property-ids-prop_id)
15. [Network / RUDP Opcodes](#15-network--rudp-opcodes)
16. [Miscellaneous Useful Offsets](#16-miscellaneous-useful-offsets)

---

## 1. Core Entity Classes

### Class Hierarchy
```
COWReplicationEntity
  └── AttackableEntity (abstract)     → Namespace: COW.GamePlay (Line 942463)
        └── Player (internal)         → Namespace: COW.GamePlay (Line 948049)
```

### AttackableEntity — `COW.GamePlay.AttackableEntity`
> Base class for all attackable entities (players, AI pawns, etc.)

| Method / Field | Offset | Return Type | Description |
|---|---|---|---|
| `get_IsDead()` | `0x680E724` | `Boolean` | Check if entity is dead |
| `set_IsDead()` | `0x680E76C` | `Void` | Set dead state |
| `GetAttackableCenterWS()` | `0x680E7F4` | `Vector3` | World-space center position |
| `GetAttackableRadius()` | `0x680E858` | `Single` | Entity radius for targeting |
| `GetHitDamagePos()` | `0x680E8AC` | `Vector3` | Hit damage world position |
| `IsVisible()` | `0x680EB54` | `Boolean` | Visibility check |
| `IsStreamerVisible()` | `0x680EC4C` | `Boolean` | Streamer-mode visibility |
| `NeedAssit()` | `0x680E918` | `Boolean` | Aim-assist eligibility |
| `CanAssitByWeapon()` | `0x680E968` | `Boolean` | Weapon aim-assist check |
| `IsSameTeamWithPlayerID()` | `0x680E9CC` | `Boolean` | Team check (ESP friend/foe) |
| `get_CanBeLockedByAimAssist()` | `0x680F11C` | `Boolean` | Can be locked by aim assist |
| `get_IsMovableEntity()` | `0x680F16C` | `Boolean` | Is movable |
| `TakeDamage()` | `0x680EAEC` | `Void` | Damage handler |
| `TakeHealing()` | `0x680EB54` | `Void` | Healing handler |
| `get_LockedAimingCollider()` | `0x680EA60` | `Collider` | Aim-locked collider |
| `set_LockedAimingCollider()` | `0x680EA68` | `Void` | Set aim-locked collider |
| **Field:** `FHMPKFMFEPM` (IsDead backing) | Field Offset: `0x7C` | `Boolean` | Dead flag |
| **Field:** `LockedAimingCollider` backing | Field Offset: `0x80` | `Collider` | Locked collider |

### IAttackableEntity Interface — `OPILIBBOEAC`
> Abstract interface (Line 942400+)

| Method | Offset | Description |
|---|---|---|
| `get_IsDead()` | `0x945F9B8` | Abstract dead check |
| `IsVisible()` | `0x945F9B8` | Abstract visibility |
| `GetAttackableRadius()` | `0x946082C` | Abstract radius |
| `GetAttackableCenterWS()` | `0x9460B88` | Abstract center position |
| `GetHitDamagePos()` | `0x9460B88` | Abstract hit pos |

---

## 2. Player Class — Fields & Properties

### `Player` — `COW.GamePlay.Player` (Line 948049)
> `internal class Player : AttackableEntity, EAHHEDNCJAL, MPICKNDAPEB, AEPAPLNNAHF, IReusableObjectOwner, IJOMOIINJGM, EHCKCDIGOGA`

### Key Fields (Field Offsets)

| Field | Offset | Type | Description |
|---|---|---|---|
| `IsFrozenKnockDown` | `0xA8` | `Boolean` | Frozen knockdown state |
| `isInZeppelin` | `0x294` | `Boolean` | In aircraft/spawn phase |
| `UseAimForwardAsForward` | `0x2D4` | `Boolean` | Aim forward override |
| `MainCameraTransform` | `0x398` | `Transform` | Main camera transform |
| `IsCadet` | `0x3B0` | `Boolean` | Is cadet/newbie |
| `PlayerID` (backing) | `0x3B8` | `IHAAMHPPLMG` | Player ID struct |
| `TeamModeID` | `0x3E4` | `UInt32` | Team mode ID |
| `IsShowEquip` | `0x3E8` | `Boolean` | Show equipment |
| `OriginalNickName` | `0x448` | `String` | Original nickname |
| `IsClientBot` | `0x450` | `Boolean` | Is bot flag |
| `JumpCount` | `0x204` | `Int32` | Jump counter |
| `UGCRequestJump` | `0x200` | `Boolean` | UGC jump request |
| `UGCStartFiring` | `0x201` | `Boolean` | UGC firing request |
| `m_KnockDownDamagePerSec` | `0x354` | `UInt32` | Knockdown DPS |
| `InventoryMap3P` | `0x230` | `LazyDictionary` | 3rd person inventory |

### Key Methods (Method Offsets)

| Method | Offset | Return | Description |
|---|---|---|---|
| `get_UserID()` | `0x684BF1C` | `UInt64` | Get user account ID |
| `GetShowUserID()` | `0x684BFC8` | `UInt64` | Display user ID |
| `get_PlayerID()` | `0x68246B8` | `IHAAMHPPLMG` | Get player ID struct |
| `get_ServiceGroupID()` | `0x684C150` | `UInt64` | Service group ID |
| `get_TeamIndex()` | `0x684C254` | `Int32` | Get team index |
| `set_TeamIndex()` | `0x684C25C` | `Void` | Set team index |
| `get_KillerPlayerID()` | `0x684C270` | `IHAAMHPPLMG` | Who killed this player |
| `get_NickName()` | `0x684C3A0` | `String` | **ESP Name** — Player nickname |
| `get_FixedNickNameWithAlias()` | `0x684C454` | `String` | Fixed name with alias |
| `get_GroupName()` | `0x684C29C` | `String` | Clan/group name |
| `get_GroupNameAbbr()` | `0x684C2B4` | `String` | Clan abbreviation |
| `get_IsDoingAction()` | `0x684CA94` | `Boolean` | Is performing action |
| `get_HasVest()` | `0x684CC28` | `Boolean` | Has vest armor |
| `get_HasHelmet()` | `0x684CCF8` | `Boolean` | Has helmet armor |
| `get_IsReady()` | `0x684CF70` | `Boolean` | Is ready state |
| `get_CharacterController()` | `0x684CEC8` | `CharacterController` | Physics controller |
| `GetAttackableCenterWS()` | `0x684BDE8` | `Vector3` | **ESP** — World center pos |
| `GetAttackableRadius()` | `0x684BE40` | `Single` | Entity radius |
| `GetRuntimeMainCameraTransform()` | `0x684B5D4` | `Transform` | Runtime camera |
| `get_IsSamoAI()` | `0x684C028` | `Boolean` | Is SAMO AI bot |
| `get_IsDead()` *(inherited)* | `0x680E724` | `Boolean` | Dead check |
| `IsVisible()` *(inherited)* | `0x680EB54` | `Boolean` | **ESP** — Visibility check |
| `IsSameTeamWithPlayerID()` | `0x680E9CC` | `Boolean` | **ESP** — Team check |

### Static Events (Player Class)

| Event | Static Offset | Description |
|---|---|---|
| `m_PlayerHPChangeEvt` | `0x8` | HP change event |
| `m_PlayerFiringEvt` | `0x0` | Firing event |
| `m_PlayerAimEvt` | `0x38` | Aim event |
| `m_LocalPlayerHitEvt` | `0x98` | Local player hit event |
| `PlayerChangeTeamEvt` | `0xF0` | Team change event |
| `PlayerKillEvt` | `0xD8` | Kill event |

---

## 3. HitPart Enum (Headshot / Body Targeting)

### `HitPart` Enum (Line 9834)
> Used for drag headshot targeting — `HitPart.Head = 0` is the primary target

| Enum Value | Name | ID | Description |
|---|---|---|---|
| `Head` | Head | `0` | **🎯 HEADSHOT TARGET** |
| `Neck` | Neck | `1` | Neck area |
| `Chest` | Chest | `2` | Chest/torso |
| `Hips` | Hips | `3` | Hip area |
| `LeftArm` | Left Arm | `4` | Left upper arm |
| `LeftForeArm` | Left Forearm | `5` | Left forearm |
| `RightArm` | Right Arm | `6` | Right upper arm |
| `RightForeArm` | Right Forearm | `7` | Right forearm |
| `LeftUpLeg` | Left Upper Leg | `8` | Left thigh |
| `LeftLeg` | Left Leg | `9` | Left shin |
| `RightUpLeg` | Right Upper Leg | `10` | Right thigh |
| `RightLeg` | Right Leg | `11` | Right shin |
| `LeftFoot` | Left Foot | `12` | Left foot |
| `RightFoot` | Right Foot | `13` | Right foot |
| `LeftHand` | Left Hand | `14` | Left hand |
| `RightHand` | Right Hand | `15` | Right hand |
| `LeftClav` | Left Clavicle | `16` | Left shoulder |
| `RightClav` | Right Clavicle | `17` | Right shoulder |
| `NoFlag` | No Flag | `18` | No hitbox flag |
| `WeakPoint` | Weak Point | `19` | Weak point |
| `None` | None | `20` | No hit |

### ViewBoxPart Enum (Line 9867)
| Value | Name | ID |
|---|---|---|
| `Chest` | Chest | `0` |
| `Head` | Head | `1` |
| `Neck` | Neck | `2` |
| `Arm` | Arm | `3` |
| `ForeArm` | Forearm | `4` |
| `UpLeg` | Upper Leg | `5` |
| `Leg` | Leg | `6` |
| `Foot` | Foot | `7` |

### ColliderInfo Class (Line 9819)
| Field | Offset | Type | Description |
|---|---|---|---|
| `m_collider` | `0x10` | `Collider` | Physics collider |
| `m_hitBoxType` | `0x18` | `HitPart` | Which body part |

### PlayerColliderChecker (Line 9887)
| Method / Field | Offset | Description |
|---|---|---|
| `m_colliderInfoList` | `0x20` | List of ColliderInfo |
| `Start()` | `0x5067688` | Initialize |
| `ActiveColliders()` | `0x5067720` | Activate all colliders |
| `FindColliders()` | `0x5067A00` | Find colliders on model |
| `GetPartByCollider()` | `0x5067AE0` | **Get HitPart from collider** |
| `GetPartsMask()` | `0x5067B60` | Get bitmask of parts |

---

## 4. Aimbot / Aim Assist Related

### UGCAimAssistEntityRepItem (Line 307899, Namespace: COW)

| Field / Method | Offset | Type | Description |
|---|---|---|---|
| `PROP_ID_AIMASSISTDISTANCE` | const | `Int32` | Aim assist distance prop |
| `PROP_ID_AIMASSISTCENTEROFFSET` | const | `Int32` | Aim assist center offset prop |
| `AimAssistDistance` (backing) | `0x28` | `Single` | **Aim assist range** |
| `AimAssistCenterOffset` (backing) | `0x2C` | `Vector3` | **Aim center offset** |
| `get_AimAssistDistance()` | `0x7E43F74` | `Single` | Get aim distance |
| `set_AimAssistDistance()` | `0x7E43F7C` | `Void` | Set aim distance |

### Key Aim Direction Functions

| Function | Offset | Class Context | Description |
|---|---|---|---|
| `UGCAPIGetLocalAimDirection()` | (Line 1107701) | UGCUserAPI | Get local aim direction vector |
| `UGCAPILookRotation()` | (Line 1107825) | UGCUserAPI | Look rotation from vectors |
| `LookAtPosition()` | `0x507421C` | UIBluetearsSysCamera | Look at a world position |
| `LookAtTarget()` | `0x5074564` | UIBluetearsSysCamera | Look at a transform target |

### Damage Ratio Constants (Line 1029792, Enum: LILICPKJEAO)

| Value | Name | ID | Description |
|---|---|---|---|
| `Custom` | Custom | `0` | Custom damage mode |
| `WeaponDmgRatio` | Weapon Dmg Ratio | `1` | Weapon damage ratio |
| `WeaponDmgValue` | Weapon Dmg Value | `2` | Weapon damage value |
| `HitBodyRatio` | Hit Body Ratio | `3` | Body hit multiplier |
| `HitHeadRatio` | Hit Head Ratio | `4` | **HEAD hit multiplier** |

---

## 5. Drag Headshot / Crosshair Controller

### UIHudCrosshairsController (Line 555649, Namespace: COW)
> Core class for crosshair rendering, hit detection, and aim trace — key for drag headshot

#### Important Fields

| Field | Offset | Type | Description |
|---|---|---|---|
| `m_View` | `0x98` | `UIHudCrosshairsView` | Crosshair view reference |
| `m_CrosshairVisibility` | `0xA0` | `BitArrayBoolean` | Crosshair visibility states |
| `m_LastSightingState` | `0xA8` | `Boolean` | Last sighting state |
| `defaultSize` | `0xAC` | `Vector3` | Default crosshair size |
| `m_OriginAngle` | `0xE8` | `Single` | Origin angle |
| `m_OriginPos` | `0xEC` | `Vector3` | **Origin position** |
| `m_HitHintIsHeadShot` | `0x118` | `Boolean` | **Is headshot flag** |
| `m_HitHintDelayId` | `0x11C` | `UInt32` | Hit hint delay |
| `m_HitHintHeadshotDelayId` | `0x124` | `UInt32` | Headshot hint delay |
| `m_KillHintDelayId` | `0x128` | `UInt32` | Kill hint delay |
| `m_CurAimType` | `0x14C` | `Int32` | Current aim type |
| `m_IsFiring` | `0x17A` | `Boolean` | Is firing |
| `m_AimCenterMap` | `0x180` | `Dictionary` | **Aim center mapping** |
| `m_AimMap` | `0x188` | `Dictionary` | **Aim mapping** |
| `m_AimScaleMap` | `0x190` | `Dictionary` | Aim scale mapping |
| `m_AimColorMap` | `0x198` | `Dictionary` | Aim color mapping |
| `m_LastAimTargetPlayerID` | `0x200` | `IHAAMHPPLMG` | **Last aim target player** |
| `heightScale` | `0x218` | `Single` | Height scale |
| `m_ScopeOpeningVFXResID` | `0x290` | `ResourceID` | Scope opening VFX |
| `m_ScopeVFXResID` | `0x2A0` | `ResourceID` | Scope VFX resource |
| `AimTraceCloseMark` | `0x3B0` | `GameObject` | (from view, Line 816108) |

#### Important Methods

| Method | Offset | Description |
|---|---|---|
| `OnUIInit()` | `0x4910C78` | UI initialization |
| `FrameTick()` | `0x49155EC` | **Per-frame update tick** |
| `Update()` | `0x491E644` | Unity update |
| `ChangeColor()` | `0x491B63C` | Change crosshair color |
| `OnUpdateAimTraceClosePos()` | `0x49239F0` | **Aim trace close position update** |
| `CheckIsWallPenetratable()` | `0x491DCE0` | Wall penetration check |
| `GetTraceDirection()` | `0x491E424` | **Get trace/aim direction** |
| `LocalPlayerHitEffect(isHeadShot)` | `0x4921BB8` | **Hit effect with headshot flag** |
| `LocalPlayerHitEffect()` | `0x4921DA8` | Hit effect (no HS) |
| `OnLocalPlayerHitOthers()` | `0x49225CC` | **Local player hit others event** |
| `OnLocalPlayerKillOthers()` | `0x4922C0C` | Kill others event |
| `OnLocalPlayerKnockDownOthers()` | `0x4923180` | Knockdown event |
| `OnSightingStateChanged()` | `0x491E7F4` | Sighting state change |
| `TurnOffSighting()` | `0x4914C90` | Turn off scope |
| `OnSightingFired()` | `0x4920FC0` | Scope fire event |

#### Crosshair Color Constants (Static)

| Constant | Static Offset | Description |
|---|---|---|
| `AIM_COLOR_NO_TARGET` | `0x0` | No target color |
| `AIM_COLOR_HAS_TARGET` | `0x10` | **Has target color (Red)** |
| `AIM_COLOR_AIM_OBJECT` | `0x20` | Aim at object |
| `AIM_COLOR_AIM_HEAL` | `0x30` | Aim at heal target |
| `GUNSIGHTCENTER_COLOR_HAS_TARGET` | `0x90` | Gun sight center target |

### Related Config Values

| Config | Offset | Description |
|---|---|---|
| `CrossHairMoveFixSpeed` | Static `0x17C` | **Crosshair move fix speed** |
| `CrossHairNullTargetDefaultAimingRed` | Static `0x25B0` | Null target default aiming red |
| `CrosshairCenterAimTraceCloseMark` | Static `0x3AF0` | Center aim trace close |
| `EnableNewCrossHairTypeAimColor` | Static `0x28A0` | New crosshair aim color |
| `ShowCrosshairPenetrateStatus` | Static `0x3076` | Penetration status |

---

## 6. ESP — Name, Box, Lines, Distance

### ESP Name Sources

| Class / Method | Offset | Description |
|---|---|---|
| `Player.get_NickName()` | `0x684C3A0` | **Primary: Player name** |
| `Player.OriginalNickName` | Field `0x448` | Original nickname field |
| `Player.get_FixedNickNameWithAlias()` | `0x684C454` | Name with alias |
| `PlayerNameIcon` class | (Line 3743) | In-game name icon display |
| `InitShowData(userID, playerID, nickName, ...)` | (Line 11823) | Init name display data |

### ESP Position (World Coordinates)

| Method / Field | Offset | Description |
|---|---|---|
| `AttackableEntity.GetAttackableCenterWS()` | `0x680E7F4` | **Entity world center** |
| `Player.GetAttackableCenterWS()` | `0x684BDE8` | **Player world center** |
| `AttackableEntity.GetHitDamagePos()` | `0x680E8AC` | Hit damage position |
| `Player.MainCameraTransform` | Field `0x398` | Camera transform |
| `GetRuntimeMainCameraTransform()` | `0x684B5D4` | Runtime camera transform |

### ESP Visibility / Team Check

| Method | Offset | Description |
|---|---|---|
| `AttackableEntity.IsVisible()` | `0x680EB54` | **Is entity visible** |
| `AttackableEntity.get_IsDead()` | `0x680E724` | **Is entity dead** |
| `AttackableEntity.IsSameTeamWithPlayerID()` | `0x680E9CC` | **Same team check** |
| `Player.get_TeamIndex()` | `0x684C254` | **Team index** |
| `Player.IsClientBot` | Field `0x450` | Is bot |
| `Player.get_IsSamoAI()` | `0x684C028` | Is SAMO AI |

### ESP Box — DrawBox / DrawSphere (Lines 1687–1714)

| Class | Method | Offset | Description |
|---|---|---|---|
| `DrawBox` | `OnDrawGizmos()` | `0x336FCDC` | Draw box gizmo |
| `DrawBox` | `LineColor` field | `0x20` | Box line color |
| `DrawSphere` | `OnDrawGizmos()` | `0x336FDE0` | Draw sphere gizmo |
| `DrawSphere` | `LineColor` field | `0x20` | Sphere line color |

### ESP Lines — GL Drawing (Line 7967+)

| Function | Offset | Description |
|---|---|---|
| `DrawLine(start, end, color)` | (Line 7967) | Draw colored line |
| `DrawLine(start, end, color, duration)` | (Line 7969) | Draw line with duration |
| `DrawLine(start, end)` | (Line 7971) | Draw line default |
| `DrawLine(start, end, color, duration, depthTest)` | (Line 7973) | Full draw line |

### ESP Distance

| Method / Field | Offset | Description |
|---|---|---|
| `GetDistance2D()` | (Line 74974) | **2D distance between vectors** |
| `m_distanceToCamera` | Field `0x8C` | Distance to camera |
| `m_distanceToCamera` (alt) | Field `0x7C` | Alt distance to camera |
| `m_DistanceToObject` | Field `0xD0` | Distance to target object |
| `GetDistanceToListener()` | (Line 30175+) | Distance to audio listener |

---

## 7. Camera & World-to-Screen

### Main Camera References

| Field / Method | Offset | Class | Description |
|---|---|---|---|
| `m_mainCamera` | `0x28` | (Line 30722) | Main camera reference |
| `GetMainCamera()` | (Line 31025) | Static | **Get main camera** |
| `m_MainCamera` | `0x50` | (Line 892657) | Main camera |
| `m_MainCamera` | `0x158` | (Line 462295) | Alt camera ref |
| `MainCamera` | `0x20` | (Line 447351) | Public camera |
| `Player.MainCameraTransform` | `0x398` | Player | Player camera transform |
| `SetMainCamera()` | (Line 1111806) | | Set main camera |

### World-to-Screen Point Functions

| Function | Offset / Line | Description |
|---|---|---|
| `Camera.WorldToScreenPoint()` | (Line 1504851) | **Unity Camera.WorldToScreenPoint** |
| `Camera.ScreenToWorldPoint()` | (Line 1504857) | **Unity Camera.ScreenToWorldPoint** |
| `UGCAPIWorldToScreenPoint()` | (Line 1108179) | UGC world-to-screen API |
| `UGCAPIScreenToWorldPoint()` | (Line 1107965) | UGC screen-to-world API |

---

## 8. Damage System (DamageInfo)

### ELMGJKHIIAA — DamageInfo (Line 1029707, Namespace: COW.GamePlay)
> Core damage information class — passed to `TakeDamage()`

| Field | Offset | Type | Description |
|---|---|---|---|
| `DBLBLKADCNP` | `0x10` | `Int32` | Damage value |
| `KENBMOOEHBG` | `0x14` | `DBNMCJLEFJI` | Damage type enum |
| `JANPNJIFOJJ` | `0x18` | `String` | String param |
| `NNNADMOFPIE` | `0x20` | `Boolean` | Boolean flag |
| `DHGCIEKPBFA` | `0x28` | `IHAAMHPPLMG` | Attacker Player ID |
| `GPBDEDFKJNA` | `0x40` | `GPBDEDFKJNA` | Weapon reference |
| `PIAMIOFEBKF` | `0x48` | `Int32` | Weapon data ID |
| `CNEICNJFGLM` | `0x4C` | `Vector3` | Hit position |
| `HECJHKEDFEB` | `0x58` | `Vector3` | Hit direction |
| `JNLGFLFLBHO` | `0x64` | `Vector3` | Hit normal |
| `ACAKHEABPEJ` | `0x70` | `Int16` | Hit part flags |
| `MJIHLDJNHLF` | `0x72` | `Boolean` | Is headshot flag |
| `LOKIMAEAPCB` | `0x74` | `Int32` | Extra param |
| `FHLFLAHCIBN` | `0x78` | `LazyDictionary` | Extra data |

### Key DamageInfo Methods

| Method | Offset | Description |
|---|---|---|
| `AIDDJILKFIJ()` (static, Player) | `0x7037328` | **Calculate damage to player** |
| `EIHCOMDNIGJ()` (static, Entity) | `0x70374C4` | **Calculate damage to entity** |
| `FEACNFPMKOA()` | `0x7036F44` | Damage factor calculation |
| `KEKANOPAGCL()` | `0x70371A4` | Damage factor by player |
| `HPGMEMPFIPD()` | `0x70372BC` | Check damage info validity |
| `GEPFDDIOPAH()` | `0x7038C3C` | Get hit body part |
| `AKFDHJKKNKC()` | `0x703A6F4` | Apply/reset damage info |
| `.ctor()` | `0x703A970` | Constructor |

---

## 9. Weapon Dynamic Info

### MKFEKBKJCKE — WeaponDynamicInfo (Line 976015, Namespace: COW.GamePlay)
> Weapon runtime state data — spread, recoil, etc.

| Field | Offset | Type | Likely Purpose |
|---|---|---|---|
| `AHFNKDJFBEA` | `0x10` | `Single` | **Weapon spread / accuracy** |
| `BOJDJLMBIMB` | `0x14` | `Int32` | Weapon state int |
| `GFPPJCPHMHE` | `0x18` | `Int32` | Weapon param |
| `HDLKIEHBAKG` | `0x1C` | `Single` | **Recoil value** |
| `HJMDIBKNPLO` | `0x20` | `Single` | Recoil recovery |
| `CNNNMCAMAEM` | `0x24` | `Single` | Spread factor |
| `GHNEHECJLNM` | `0x28` | `Single` | Spread multiplier |
| `EDHBKJJPLCP` | `0x2C` | `Single` | Accuracy param |
| `IKJJGKIEDNN` | `0x30` | `Single` | Aim sway |
| `PCBKGKIIDKO` | `0x34` | `Single` | Movement penalty |
| `GFPECMNILBK` | `0x38` | `Single` | Fire interval modifier |
| `.ctor()` | `0x6B8831C` | | Constructor |

### MANEMECPKIO — Weapon Visual Data (Line 976733)
> Weapon resource IDs and visual state

| Field | Offset | Type | Description |
|---|---|---|---|
| `GGDMCGNPBJI` | `0x10` | `ResourceID` | Weapon model resource |
| `GONFOBPABEK` | `0x14` | `ResourceID` | Weapon particle |
| `LDDJHKBBMHF` | `0x18` | `ResourceID` | Weapon fire effect |
| `KFGENJJPOIB` | `0x1C` | `ResourceID` | Weapon fire sound |
| `DLFCGGCDEJL` | `0x20` | `ResourceID` | Weapon default |
| `DMPLKKCJLOL` | `0x48` | `Boolean` | State boolean |
| `PIJFJLNCBMP` | `0x49` | `Boolean` | State boolean |

### Weapon Fire Events

| Event / Method | Offset / Line | Description |
|---|---|---|
| `OnFireIntervalChangeEvent` | Field `0x38` | Fire interval changed |
| `OnFireChangeEvent` | Field `0x30` | Fire state changed |
| `OnFireSwitchChangeEvent` | Field `0x38` | Fire switch changed |
| `WeaponFireIntervalScale` buff | (Line 83115) | Buff: fire interval scale |
| `IgnoreWeaponFireSpeedScale` buff | (Line 89721) | Buff: ignore fire speed |

---

## 10. Fog / Visibility Control

### Fog Settings (Lines 6732–6922)

| Field / Method | Offset | Class | Description |
|---|---|---|---|
| `defalutFogStartDistance` | `0xEC` | | Default fog start |
| `defalutFogEndDistance` | `0xF0` | | Default fog end |
| `ChangeFogDistance(start, end)` | (Line 6810) | | **Change fog distance** |
| `fogStartDistance` | `0x44` | | Fog start distance |
| `fogEndDistance` | `0x48` | | Fog end distance |
| `fogEnable` | `0x4D` | | **Fog enable/disable** |
| `fogMode` | `0x50` | | Fog mode |
| `fogDensity` | `0x54` | | Fog density |
| `fogColor` | `0x6C` | | Fog color |
| `enableUGCFogFeature` | `0x4C` | | UGC fog feature |

### CameraFogSetting (Line 30998)
| Field | Offset | Description |
|---|---|---|
| `needFog` | `0x20` | Need fog flag |
| `doWeHaveFogInScene` | `0x21` | Fog in scene |

---

## 11. Sensitivity & Camera Control

### UIBluetearsSysCamera (Line 10649)
> Camera rotation and zoom control

| Field | Offset | Type | Description |
|---|---|---|---|
| `enableRotation` | `0x20` | `Boolean` | Rotation enabled |
| `rotationSensitivityX` | `0x24` | `Single` | **X sensitivity** |
| `rotationSensitivityY` | `0x28` | `Single` | **Y sensitivity** |
| `rotationDeadZoneX` | `0x2C` | `Single` | X dead zone |
| `rotationDeadZoneY` | `0x30` | `Single` | Y dead zone |
| `rotationSmoothTime` | `0x34` | `Single` | Smooth time |
| `zoomSensitivity` | `0x50` | `Single` | Zoom sensitivity |
| `minZoomDistance` | `0x54` | `Single` | Min zoom distance |
| `maxZoomDistance` | `0x58` | `Single` | Max zoom distance |
| `minFOV` | `0x60` | `Single` | Min field of view |
| `maxFOV` | `0x64` | `Single` | Max field of view |
| `m_Camera` | `0x88` | `Camera` | Camera reference |

| Method | Offset | Description |
|---|---|---|
| `SetRotationSensitivityX()` | `0x5073EF8` | Set X sensitivity |
| `SetRotationSensitivityY()` | `0x5073F08` | Set Y sensitivity |
| `SetRotationSensitivity()` | `0x5073F18` | Set both sensitivities |
| `SetZoomSensitivity()` | `0x50740E8` | Set zoom sensitivity |
| `ResetRotation()` | `0x50740B4` | Reset rotation |
| `ResetZoom()` | `0x507421C` | Reset zoom |
| `LookAtPosition()` | `0x507421C` | Look at world position |
| `LookAtTarget()` | `0x5074564` | Look at target transform |

---

## 12. Guest Reset / Account Functions

### Debug Commands Class (Line 388200+)
> Contains `Cmd_ResetGuest` and other debug commands

| Field | Line | Description |
|---|---|---|
| `Cmd_ResetGuest` | 388223 | **Guest reset command string** |
| `Cmd_ResetIngameTutorial` | 388202 | Reset tutorial |
| `Cmd_ResetTutorial` | 388220 | Reset tutorial alt |
| `Cmd_PlayerPrefsDeleteAll` | 388238 | Delete all PlayerPrefs |
| `Cmd_DebugPlatformLogin` | 388215 | Debug platform login |
| `Cmd_CompatibleLogin` | 388245 | Compatible login |
| `Cmd_OfflineTraining` | 388279 | Offline training |

### UILoginController — Guest Login (Line 606280+)

| Method | Offset | Description |
|---|---|---|
| `OnBtnGuestLogin()` | `0x4EC4210` | **Guest login button handler** |
| `ProcessGuestRestore()` | `0x4EC431C` | **Process guest restore** |
| `GuestLogin()` | `0x4EC45E8` | **Execute guest login** |
| `OnMigrateGuestResult()` | `0x4EC46D8` | Guest migration result |
| `GuestRestoreTryAgain()` | `0x4EC4BF0` | Guest restore retry |
| `OnGuestRestorePrompted()` | `0x4EC4EDC` | Guest restore prompt |
| `RestorePlatformLogin()` | `0x4EC1480` | Restore platform login |
| `AutoLogin()` | `0x4EC3AA8` | Auto login |
| `ManualLogin()` | `0x4EC3C3C` | Manual login |

### PlatformGuestBindReq (Line 156895, Namespace: proto)

| Field | Offset | Type | Description |
|---|---|---|---|
| `account_id` | `0x10` | `UInt64` | Account ID |
| `region` | `0x18` | `String` | Region |
| `guest_open_id` | `0x20` | `String` | Guest open ID |
| `guest_platform_type` | `0x28` | `UInt32` | Guest platform type |
| `guest_access_token` | `0x30` | `String` | Guest access token |
| `access_token` | `0x38` | `String` | Access token |
| `open_id` | `0x40` | `String` | Open ID |
| `platform_type` | `0x48` | `UInt32` | Platform type |
| `uid` | `0x50` | `UInt64` | UID |
| `nickname` | `0x68` | `String` | Nickname |
| `.ctor()` | `0x5355910` | | Constructor |

### Guest Account Delete (Line 499529+)

| Method | Offset | Description |
|---|---|---|
| `IsGuestAccountDeleteEnabledInCurrentRegion()` | `0x431D788` | Check if enabled |
| `ShowDeleteGuestAccountConfirmation()` | `0x431CA3C` | Show confirmation |
| `OnConfirmDeleteGuestAccount()` | `0x431E04C` | **Confirm delete guest** |

### Guest Check Functions

| Method | Offset / Line | Description |
|---|---|---|
| `IsGuest()` | (Line 242934) | Check if guest |
| `IsGuest()` | (Line 379937) | Alt guest check |
| `IsGuest()` | (Line 547836) | Alt guest check |
| `m_isGuest` field | `0x190` | Guest flag |
| `m_IsGuest` field | `0x120` | Alt guest flag |
| `GuestPlayLadderMatchLevelLimit` | Static `0x75C` | Guest ladder level limit |

### Platform Types (Line 335552)

| Constant | Value | Description |
|---|---|---|
| `Guest` | `0` | Guest account |
| `GarenaGuest` | `4` | Garena guest |

---

## 13. Teleport / SafeZone

### Teleport Functions

| Method / Field | Offset / Line | Description |
|---|---|---|
| `Teleport()` | (Line 14613) | Execute teleport |
| `Teleport()` | (Line 14873) | Alt teleport |
| `RUDP_TELEPORT_PLAYER` | Opcode `145` | Network teleport |
| `TeleportContainer` | Field `0x50` | Teleport container GO |

### SafeZone

| Field | Offset | Description |
|---|---|---|
| `SafeZoneCenter` | `0x38` | Safe zone center transform |
| `SafeZoneRadius` | `0x40` | Safe zone radius |
| `ESafeZoneType.Circle` | `0` | Circle zone |
| `ESafeZoneType.Rect` | `1` | Rect zone |
| `RUDP_SAFEZONE_KILL_PENALTY` | Opcode `446` | SafeZone kill penalty |

---

## 14. Useful Property IDs (PROP_ID)

### UGCAIRepItem Properties (Line 307987, Namespace: COW)

| Property | Description |
|---|---|
| `PROP_ID_HP` | Health points |
| `PROP_ID_HPMAX` | Max health points |
| `PROP_ID_HOSTTEAMENTITY` | Host team entity |
| `PROP_ID_SPAWNPOS` | Spawn position |
| `PROP_ID_ATTACKDAMAGE` | Attack damage |
| `PROP_ID_ATTACKINTERVAL` | Attack interval |
| `PROP_ID_ATTACKRANGE` | Attack range |
| `PROP_ID_WANDERRANGE` | Wander range |
| `PROP_ID_DETECTRANGE` | Detection range |
| `PROP_ID_RUNSPEED` | Run speed |
| `PROP_ID_ENABLEDEADDROP` | Enable dead drop |
| `PROP_ID_ISGOD` | **God mode flag** |
| `PROP_ID_INJUREDSCALE` | Injured scale |
| `PROP_ID_TEAMINDEX` | Team index |
| `PROP_ID_CHASETARGET` | Chase target |
| `PROP_ID_ATTACKTARGET` | Attack target |

### HUD Properties

| Property | Line | Description |
|---|---|---|
| `PROP_ID_HP` | 307990 | HP display |
| `PROP_ID_HPMAX` | 307991 | Max HP |
| `PROP_ID_MAXHP` | 315091 | Max HP alt |
| `PROP_ID_POSITION` | 315312 | Position |
| `PROP_ID_NAME` | 308154 | Name display |
| `PROP_ID_TEAM` | 311802 | Team |
| `PROP_ID_ISVISIBLE` | 315975 | Visibility |
| `PROP_ID_ALLPLAYERS` | 311529 | All players list |
| `PROP_ID_PLAYERLIST` | 324308 | Player list |
| `PROP_ID_SPEED` | 308045 | Speed |

---

## 15. Network / RUDP Opcodes

### Key RUDP Network Opcodes (Enum: OPNCEEBBMJH)

| Opcode | Value | Description |
|---|---|---|
| `RUDP_TAKE_DAMAGE` | `106` | Take damage |
| `RUDP_TELEPORT_PLAYER` | `145` | Teleport player |
| `RUDP_SAFEZONE_KILL_PENALTY` | `446` | SafeZone penalty |
| `UDP_VEHICLEWEAPONFIRE_STATE_SYNC` | `2069` | Vehicle weapon fire |
| `RUDP_C2S_REFRESH_LUCKYDRAWBOX` | `646` | Refresh lucky draw |
| `RUDP_C2S_BUY_LUCKYDRAWBOX` | `647` | Buy lucky draw |

---

## 16. Miscellaneous Useful Offsets

### Bone System

| Method / Field | Offset / Line | Description |
|---|---|---|
| `GetBoneByName(boneName)` | (Line 5536) | Get bone transform by name |
| `GetBonePoses()` | (Line 43109) | Get all bone matrices |
| `m_Bones` dictionary | Field `0x50` | Bone dictionary |
| `AnimationBaseSpeed` | Field `0x4C` | Animation base speed |

### PlayerNameIcon (Line 3743)
| Field | Type | Description |
|---|---|---|
| Class inherits `MonoBehaviour` | | Player name icon display |

### Gizmo Drawing
| Method | Offset | Description |
|---|---|---|
| `DrawBox.OnDrawGizmos()` | `0x336FCDC` | Draw box wireframe |
| `DrawSphere.OnDrawGizmos()` | `0x336FDE0` | Draw sphere wireframe |

### UMA / Avatar

| Field | Offset | Description |
|---|---|---|
| `isLocalPlayer` | `0x80` | Is local player (UMA) |
| `m_IsLocalPlayerUma` | `0xE0` | Is local player UMA |

### Explosive Damage Data (Line 9625+)

| Field | Offset | Type |
|---|---|---|
| `minDamage` | `0x18` | `Single` |
| `maxDamage` | `0x1C` | `Single` |
| `ExplodeDamage` | `0x18` | `UInt32` |
| `BurnDamage` | `0x28` | `UInt32` |

### Speed / Movement Data (Line 3036)

| Field | Offset | Description |
|---|---|---|
| `moveSpeedScale` | `0x20` | Movement speed scale |

### Buff Conditions (Enum constants)

| Constant | Value | Description |
|---|---|---|
| `EBuffCond_OwnerPlayerIsDead` | `21` | Buff: owner is dead |
| `EBuffBehavior_WeaponFireIntervalScale` | `105` | Weapon fire interval |
| `EBuffActionType_IgnoreWeaponFireSpeedScale` | `27` | Ignore fire speed |

---

> **📝 Note**: Obfuscated field/method names (e.g., `ELMGJKHIIAA`, `MKFEKBKJCKE`) are the result of il2cpp name obfuscation. The actual functionality is determined by analyzing the class hierarchy, field types, and usage context within the dump.
>
> **🔄 Version**: OB53 — 64-Bit ARM Architecture
